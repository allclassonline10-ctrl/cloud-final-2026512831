# Evidence status — SenseCloud S02

## Professor-required evidence

The user supplied an archive named `Evidence.zip` containing exactly these ten original PNG screenshots. The professor's requested evidence list is limited to these ten items:

1. Wokwi Serial Monitor — sensor telemetry sent.
2. Azure IoT Hub — telemetry messages received/sent metric.
3. Azure Blob Storage — archived telemetry files.
4. Cosmos DB Data Explorer — a document showing `absHumidity` and `status`.
5. Azure Function Log Stream — Function processing evidence.
6. Live Dashboard — live data, status colour, trend indicator and chart.
7. Logic App Alert Email — subject `[S02] Mushroom ALERT`.
8. Azure Monitor Silent-device Alert Email — alert for 15 minutes without telemetry.
9. Selected Extension (C3) — History API and historical chart.
10. Azure Cost Management — remaining credit evidence.

The supplied ZIP contains the ten named PNGs. Keep the screenshots genuine and unaltered. The professor's stated requirements do not request blurring. Do not blur or remove project evidence values. For a public repository, consider repository visibility if screenshots expose account/resource identifiers; never publish credentials, access keys, SAS tokens, connection strings or Function keys.

## Binary upload status

The evidence archive was received in the conversation. This index does not itself contain the PNG binary files. The PNGs still need to be committed into the repository's `Evidence/` folder before they can be viewed directly on GitHub.

## Other project verification

The two professor test vectors were supplied with matching Cosmos DB records:
- 18°C / 90% RH → 13.82 g/m³, `GOOD`.
- 15°C / 60% RH → 7.69 g/m³, `TOO DRY`.

The remaining separate project deliverable previously identified was the genuine demo video (maximum five minutes).
