# Repository secret-audit record — 14 December 2026

Repository: https://github.com/allclassonline10-ctrl/cloud-final-2026512831

## Checks completed

1. Reviewed the current tracked firmware source. The checked-in `DEVICE_KEY` value is the literal placeholder `PASTE_ACTIVE_IOT_HUB_DEVICE_PRIMARY_KEY_HERE`, not an active key.
2. Reviewed `.gitignore`. It excludes `local.settings.json`, `.env*`, `secrets.json`, common private-key/certificate extensions, and local runtime files.
3. Searched the repository's indexed current code for `SharedAccessKey`, `AccountKey`, `SharedAccessSignature`, `BEGIN PRIVATE KEY`, and `DEVICE_KEY`. No matching indexed results were returned.
4. Reviewed the diffs for the 30 most recent commits returned by GitHub commit search. The scan looked for obvious IoT connection-string keys, SAS signatures, account keys, PEM private-key headers, and non-placeholder firmware `DEVICE_KEY` assignments. No such patterns were found in those 30 commit diffs.
5. The most recent commits reviewed include the S02 calculation check, firmware key-safety documentation, README/checklist updates, dashboard changes and submission documentation.

## Scope and limitations

This is a documented pattern-based review, not a cryptographic guarantee that the repository has never contained a secret. It does not detect every possible encoding, renamed variable, binary asset, secret split across lines, or credential stored outside the reviewed commit window. GitHub's code search index can also omit unindexed files.

No active credential value is reproduced in this report. If a real device key or connection string was ever pushed to GitHub, rotate/revoke it in Azure even if it is no longer present in the latest version.

## Result

- Current source placeholder: PASS
- `.gitignore` common secret exclusions: PASS
- Indexed current-code keyword searches: no hits
- Latest 30 commit diffs pattern scan: no obvious secret-pattern hits
- Full historical secret assurance: NOT CERTIFIED; use a dedicated local history scanner (for example Gitleaks) against a full clone and all refs before claiming a complete audit.
