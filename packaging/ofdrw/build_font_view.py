"""Build a separately identified, reproducible MIT-licensed OFDRW adapter jar."""
import argparse
import hashlib
import os
import subprocess
import tempfile
import zipfile
from pathlib import Path


HERE = Path(__file__).resolve().parent
SOURCE = "org/ofdrw/converter/pdf/write/PdfFontFactory.java"
PINNED_SOURCE = "907cb3f80dd62a425def4b6c6d48e56c3ae44bde14938b3e213161e92fdf307e"
NOTICE = b"""Shuicanmou offline OFD converter - modified font storage implementation.
Derived from org.ofdrw:ofdrw-converter:2.5.1, copyright (c) 2020 Quan guanyu.
Source: https://github.com/ofdrw/ofdrw/tree/2.5.1
Change: keep independent read views of embedded font bytes in PDFBox 3.0.8.
Original OFDRW and Apache PDFBox JARs and their notices are separately included.
"""


def hash_bytes(data):
    return hashlib.sha256(data).hexdigest()


def require_hash(path, expected):
    if hash_bytes(path.read_bytes()) != expected:
        raise ValueError(f"Unexpected build input: {path.name}")


def build(source_jar, runtime, ecj, compiler_api, out):
    if out.exists():
        raise FileExistsError(out)
    require_hash(source_jar, PINNED_SOURCE)
    require_hash(runtime / "lib/ofdrw-converter-2.5.1.jar", "3e6150d3daf21685e1db81d5502a90dc8265f742c83b4070a01bdc92f386b668")
    require_hash(runtime / "lib/pdfbox-3.0.8.jar", "97647cfbde61ebcfc06b4cf8c9b0ffcaaee073396eceb4a7f6836a9b9128903c")
    require_hash(ecj, "b89df382369f2d16b19b67085426dc0fb7401fe1ad9fba1806af4e9729f5d1c0")
    require_hash(compiler_api, "860be0788d0085713e8b6a7cc7d7dea8949b84679378b8b9967b462a37517e92")
    license_bytes = (HERE / "LICENSE").read_bytes()
    if hash_bytes(license_bytes.replace(b"\r\n", b"\n")) != "94557368e78afdae1d2eb6cef65907a263573ea81da0d6f35f5cb7f1c7b1ce9c":
        raise ValueError("Upstream MIT license differs")
    with zipfile.ZipFile(source_jar) as archive:
        original = archive.read(SOURCE)
    if hash_bytes(original) != "cf5e641da47f4ed7b2a5db990719c2771367cb0aeba94bf9f34f555f16311d46":
        raise ValueError("Upstream source differs")
    out.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=out.parent) as temporary:
        temp = Path(temporary)
        source = temp / SOURCE
        source.parent.mkdir(parents=True)
        source.write_bytes(original)
        subprocess.run(["git", "apply", str(HERE / "font-view.patch")], cwd=temp, check=True)
        output = temp / "classes"
        output.mkdir()
        dependencies = os.pathsep.join(str(p) for p in sorted((runtime / "lib").glob("*.jar")))
        java = runtime / "jre/bin/java.exe"
        subprocess.run([str(java), "-Duser.home=" + str(temp), "-Djava.io.tmpdir=" + str(temp),
                        "-cp", os.pathsep.join(map(str, (ecj, compiler_api))),
                        "org.eclipse.jdt.internal.compiler.batch.Main", "-proc:none", "-g:none",
                        "-source", "1.8", "-target", "1.8", "-encoding", "UTF-8",
                        "-classpath", dependencies, "-d", str(output), str(source)], check=True)
        binary = SOURCE.replace(".java", ".class")
        contents = {binary: (output / binary).read_bytes(), "META-INF/LICENSE": license_bytes.replace(b"\r\n", b"\n"),
                    "META-INF/NOTICE": NOTICE}
        if hash_bytes(contents[binary]) != "f0bdeeda4c881f09dcd949fc6a93ddbc9435a978f7182f29b41dc858b974ad44":
            raise ValueError("Compiled class differs from the independently tested implementation")
        product = temp / "scm-ofd-font-view.jar"
        with zipfile.ZipFile(product, "w") as archive:
            for name, data in sorted(contents.items()):
                entry = zipfile.ZipInfo(name, (1980, 1, 1, 0, 0, 0))
                entry.create_system = 3
                entry.external_attr = 0o100644 << 16
                archive.writestr(entry, data)
        product.rename(out)
    print(hash_bytes(out.read_bytes()), out)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("source-jar", "runtime", "ecj", "compiler-api", "output"):
        parser.add_argument("--" + name, required=True, type=lambda p: Path(p).resolve())
    args = parser.parse_args()
    build(args.source_jar, args.runtime, args.ecj, args.compiler_api, args.output)
