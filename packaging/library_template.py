"""Repair the dangling ribbon relationship in the pinned original salary template."""
from hashlib import sha256
from io import BytesIO
from zipfile import ZipFile

DOCUMENT = "contracts/【制度】企业薪酬管理/业务人员激励机制.docx"
ORIGINAL = "b5fd6d6bfff18f27add1c17f2338f4ade4d6c22cfc7a9e6ff021e3f357c072ec"
RELATIONSHIP = (b'<Relationship Id="rId5" Type="http://schemas.microsoft.com/office/2006/'
                b'relationships/ui/userCustomization" Target="userCustomization/customUI.xml"/>')


def repair_document(data):
    if sha256(data).hexdigest() != ORIGINAL:
        raise ValueError("Unrecognized salary template")
    result = BytesIO()
    with ZipFile(BytesIO(data)) as original, ZipFile(result, "w") as updated:
        rels = original.read("_rels/.rels")
        if rels.count(RELATIONSHIP) != 1 or "userCustomization/customUI.xml" in original.namelist():
            raise ValueError("Unexpected ribbon relationship")
        updated.comment = original.comment
        for member in original.infolist():
            body = original.read(member)
            if member.filename == "_rels/.rels":
                body = body.replace(RELATIONSHIP, b"")
            updated.writestr(member, body)
    return result.getvalue()
