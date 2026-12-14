# Repository secret-audit record — 15 December 2026

Repository: https://github.com/allclassonline10-ctrl/cloud-final-2026512831

## Checks completed

1. Reviewed the current tracked firmware source. The checked-in `DEVICE_KEY` is the literal placeholder `PASTE_ACTIVE_IOT_HUB_DEVICE_PRIMARY_KEY_HERE`, not an active key.
2. Reviewed `.gitignore`. It excludes `local.settings.json`, `.env*`, `secrets.json`, common private-key/certificate extensions, and local runtime files.
3. Searched the indexed current code for `connection string`, `AccountKey`, and `password`; no matching files were returned for those queries. The earlier audit also searched `SharedAccessKey`, `SharedAccessSignature`, `BEGIN PRIVATE KEY`, and `DEVICE_KEY`.
4. Reviewed all 74 commits returned by the repository-scoped GitHub commit listing for the `main` branch. The older 44 commit diffs were additionally checked for IoT connection strings, SAS signatures, storage account keys, PEM private-key headers, and long literal credential assignments; the earlier audit records the same pattern review for the latest 30 diffs.
5. One SAS-pattern match in the original firmware commit is a false positive: source code constructs a SAS token at runtime, while the device key itself is a conspicuous placeholder. No live key/token value was found in the reviewed diffs.
6. GitHub branch search returned `main` as the only branch.

## Result

- Current firmware key placeholder: PASS
- Common secret exclusions in `.gitignore`: PASS
- Repository current-code keyword searches: no credential hits returned
- Commit-diff pattern review: 74/74 listed commits reviewed; no live credential identified
- Branch coverage: `main` only, as returned by GitHub branch search

## Limitations — do not overstate this result

A full Gitleaks scan over a local mirror of every ref was not run. The execution environment could not reach GitHub to clone the repository, and a local Gitleaks binary was not available. GitHub's commit listing is the 74 commits returned by its repository-scoped search; this review does not certify unreachable objects, deleted refs, binary content, unusual encodings, or credentials split across files. Therefore this is a broad commit-diff review, **not a certified full-history Gitleaks audit**.

No active credential value is reproduced here. If a real IoT Hub key, SAS token, storage key, Function key, or connection string was ever pushed publicly, rotate/revoke it in Azure even if it is no longer present.

## Evidence

- Commit history: https://github.com/allclassonline10-ctrl/cloud-final-2026512831/commits/main/
- Repository ignore rules: https://github.com/allclassonline10-ctrl/cloud-final-2026512831/blob/main/.gitignore
- Original firmware source: https://github.com/allclassonline10-ctrl/cloud-final-2026512831/blob/main/wokwi/diagram.json

## Final status

Pattern-based review completed for all 74 listed commits. Certified full-history secret scanning remains pending until Gitleaks can be run locally against a full clone/all refs.
