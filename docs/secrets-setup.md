# Local Secret Setup

## Current parser

The active Calamine Excel parser requires no license name, license key, account token, or embedded Python environment. Do not define `SYY_LIBXL_LICENSE_NAME` or `SYY_LIBXL_LICENSE_KEY` for current builds, and do not copy any historical LibXL material into deployment directories.

`SYY_EXCEL_PARSER_PATH` is an optional local executable-path override, not a secret. Release deployments place `excel-parser.exe` beside the Qt executable and should not depend on that variable.

## Secret boundary

Account, paid authorization, private-download, and update-signing secrets must stay in their authorized backend, OS credential storage, CI secret store, or signing environment. Keep values out of source, GitHub Issues, CI logs, screenshots, command-line arguments, and committed test fixtures.

The implemented phase B account backend reads production Django and PostgreSQL credentials from protected files (`BACKEND_SECRET_KEY_FILE`, `BACKEND_DB_PASSWORD_FILE`). The loopback development launcher creates its own random credentials under ignored `build/backend-local/` and restricts that directory to the current Windows user. These are separate from PPT runtime and update-signing secrets. See [backend deployment](../backend/deployment.md); never copy the local database or administrator credential file into a customer installer or production environment.

The repository intentionally provides no `.env` file. Parser tests use anonymized workbooks and generic request IDs.

The [phase C desktop account build](desktop-account-phase-c-20260914.md) stores its installation identity, random device secret and refresh token using current-Windows-user DPAPI under LocalAppData, outside version/runtime/library directories. Passwords are never persisted and access tokens remain in memory. A per-origin process lock prevents competing refresh writers. Isolated account/capacity tests generate credentials in ACL-protected ignored directories; neither the source deployment bundle nor the desktop runtime includes those directories.

## Historical cleanup

The previously exposed LibXL value is retired from the active architecture. Vendor-side revocation remains tracked in [GitHub Issue #5](https://github.com/jmgim6276-arch/caishui-suiyue/issues/5); revocation is still required even though the product no longer loads the key.
