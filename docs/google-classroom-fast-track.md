# Google Classroom fast-track — final evidence collection

This guide separates repository work from evidence that must be captured from the live Azure/Wokwi environment. Never fabricate screenshots, workflow exports, test results, resource tiers, or video links.

## 1. Export the real Logic App workflow

1. Azure Portal → Logic Apps → open `hot-temp-alert`.
2. Open **Logic app designer** (or **Code view**, depending on the portal layout).
3. Copy/export the workflow definition JSON.
4. Before committing, remove any credentials, connection secrets, SAS tokens, or secure parameter values. Keep connector references/connection resource IDs only if they are not secret.
5. Save as `logicapp/workflow-definition.json` (already committed from the JSON supplied in chat).
6. Reopen the JSON and confirm it parses. Do not replace it with a hand-written approximation.

## 2. Capture the 10 genuine screenshots

Save PNG/JPG originals in `docs/evidence/` with these exact names:

1. `01-wokwi-serial.png` — Wokwi Serial Monitor, device ID and actual telemetry send.
2. `02-iothub-metrics.png` — IoT Hub received-message metric.
3. `03-blob-archive.png` — Blob container and raw telemetry object.
4. `04-cosmos-document.png` — Cosmos DB S02 document with `absHumidity` and `status`.
5. `05-function-log.png` — successful `processTelemetry` execution.
6. `06-dashboard-live.png` — dashboard live values, status colour and trend arrow.
7. `07-logicapp-email.png` — actual received alert email (not just Logic App HTTP 200).
8. `08-monitor-email.png` — actual received silent-device alert email.
9. `09-c3-history.png` — selected date-range history chart.
10. `10-cost-management.png` — remaining Azure for Students credit.

Blur email addresses, subscription IDs if not required, device keys, connection strings, SAS tokens, Function keys and other secrets. Keep evidence authentic; do not edit values or synthesize portal screens.

## 3. Run both S02 test vectors against the deployed system

Use the project's documented calculation:
- 18°C, 90% RH → 13.82 g/m³ → GOOD.
- 15°C, 60% RH → 7.69 g/m³ → TOO DRY.

For each vector, use the project's approved test method to feed the values through the deployed processing path. Then query Cosmos DB and capture the actual document showing input temperature/humidity, `absHumidity`, and `status`. The local Node.js check in `docs/verify-s02-vectors.js` verifies arithmetic only; it is not proof of a deployed Azure Function test.

## 4. Record Azure resource inventory

For each project resource, open **Overview** and **Properties** and record the exact:
- Resource name
- Resource type
- Region
- Pricing tier / SKU / App Service plan
- Tags: `course=cloud-final`, `scenario=S02`

Include IoT Hub, Storage Account, Cosmos DB, Function App/App Service plan, SignalR, Logic App, Event Grid and Azure Monitor alert/action group. Record only values visible in the Portal; do not infer or guess.

## 5. Record the demo video (maximum 5 minutes)

Follow `docs/final-demo-script.md`. Capture the real running project. Show Wokwi, IoT Hub, Blob, Function/Cosmos DB, dashboard, actual email alerts, C3 history, cost view and repository. If MQTT disconnects during recording, state the limitation honestly and do not claim continuous stability.

Upload to Google Drive or unlisted YouTube. Set sharing so the instructor can view it, test the link in a private/incognito browser, then add the working link to README.

## 6. Secret audit — minimum checks

- Review every current tracked file for IoT Hub keys, SAS tokens, connection strings, Function keys, passwords and private keys.
- Review the full Git history, not only the default branch/current code search.
- If a secret was ever committed, removing it from the latest file is not enough: rotate/revoke it in Azure first, then clean history if required.
- Never paste live secrets into chat or commit them as examples.

## 7. Google Classroom hand-in

Attach:
- GitHub repository URL
- Project report / README (PDF if the assignment requires a PDF)
- The 10 evidence images (or one ZIP containing them, if allowed)
- Logic App workflow JSON export (secret-free)
- Demo video link
- Any separate files explicitly required by the Classroom assignment

After uploading, reopen the assignment and verify that each attachment/link is present and accessible.
