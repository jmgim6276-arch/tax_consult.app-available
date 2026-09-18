# Historical financial chart contract

Issue: [#13](https://github.com/jmgim6276-arch/caishui-suiyue/issues/13).

These nine fixtures contain synthetic data only. They were captured from the supplied archived `cwtjdccw.cpp` through pyecharts **2.0.8**, after its actual JavaScript serialization. They cover six themes, positive/negative earnings and equity, and all eleven series types used by the financial source (Grid is a composition).

The C++ compiler under test never invokes Python. Node and Acorn are development-only dependencies. Build `../historical-chart-compiler.pro` with the repository's Qt toolchain, then run from the repository root:

```powershell
npm.cmd ci --prefix tests/report-oracle
node tests/report-oracle/check.mjs build/chart-contract/release/historical-chart-compiler.exe
```

Set the Qt runtime DLL directory on PATH before running the executable. The script compares every option, series, datum, legend, axis, theme and dimension against the oracle. Callback JavaScript is compared as syntax trees, preserving strings, operators and function logic while ignoring quote style and source positions. Only each word-cloud point's random RGB is normalized; both sides must satisfy the original 0..160 channel bounds. Unsupported imports, constructors, options, methods and malformed strings must fail cleanly.

The full local characterization additionally exercised **48** combinations: 2 financial states × 4 controlled random seeds × 6 themes. It compared the archived and adapted source's entire chart notation and HTML template before compiling charts. Random integer entry points in `CWTJ_Base`, `CWTJ_MS`, `CWTJ_ZB`, and the two time-seeded shuffles were controlled in **test copies only**. The product retains original randomness. Nine representative outputs are retained here to keep routine regression tests small; `fixtures/manifest.json` records capture hashes.

`export-chart-schema.py` reproduces the option defaults and keyword paths with pyecharts 2.0.8 installed in a separate development environment. Its synthetic x/1 defaults are embedded as `app/historical-chart-schema.json`; no Python package or interpreter is required by the product.

The oracle proves preservation of the covered financial source behavior, not independent accounting correctness. Tax HTML and Smart Tax reports have separate oracles; original PPT reuse has its own runtime, template-package and mixed-page checks, while full cross-format parity remains pending. Current format boundaries are recorded in [report parity](../../docs/report-parity.md), and historical financial quirks in `docs/original-financial-html-20260907.md`.
