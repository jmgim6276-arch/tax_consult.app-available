# Local Secret Setup

## Current parser

The active Calamine Excel parser requires no license name, license key, account token, or embedded Python environment. Do not define `SYY_LIBXL_LICENSE_NAME` or `SYY_LIBXL_LICENSE_KEY` for current builds, and do not copy any historical LibXL material into deployment directories.

`SYY_EXCEL_PARSER_PATH` is an optional local executable-path override, not a secret. Release deployments place `excel-parser.exe` beside the Qt executable and should not depend on that variable.

## Secret boundary

Future account, paid authorization, private-download, or update-signing credentials must stay in the authorized backend, CI secret store, or signing environment. Keep values out of source, GitHub Issues, CI logs, screenshots, command-line arguments, and test fixtures.

The repository intentionally provides no `.env` file. Parser tests use anonymized workbooks and generic request IDs.

## Historical cleanup

The previously exposed LibXL value is retired from the active architecture. Vendor-side revocation remains tracked in [GitHub Issue #5](https://github.com/jmgim6276-arch/caishui-suiyue/issues/5); revocation is still required even though the product no longer loads the key.
