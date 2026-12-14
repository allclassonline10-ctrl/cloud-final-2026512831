# Fast-track: finish the 8 remaining actions

Repository: https://github.com/allclassonline10-ctrl/cloud-final-2026512831  
Azure subscription: Azure for Students  
Scenario: S02 — Oyster Mushroom Farm  
Device: `s02-2026512831`

The repository already contains the firmware, Functions, dashboard, Logic App workflow JSON, C3 history code, README, evidence index and demo script. Do not rebuild Azure resources or create new paid resources. The project brief says to reuse the existing free IoT Hub/Cosmos DB resources, avoid premium/fixed-hourly-cost services, and keep the project resources running until grading.

## 1. IoT Hub Metrics screenshot

1. Azure Portal → IoT hubs → `nazmul-iot87`.
2. Open **Overview** and then **Monitoring → Metrics**.
3. Set a recent time range that includes the latest Wokwi test.
4. Select the available telemetry/message-received metric and apply it. Show a non-zero count or visible activity.
5. Keep the resource name and chart time range visible; hide subscription identifiers if needed.
6. Save as `docs/evidence/02-iothub-metrics.png`.

## 2. Blob Storage archive screenshot

1. Azure Portal → Storage accounts → `nazmuliot87`.
2. Open **Data storage → Containers**.
3. Open the existing IoT Hub archive container (do not create a new container).
4. Open the date/hour folder if the archive uses folders.
5. Show the container path and at least one actual raw telemetry blob/file.
6. Save as `docs/evidence/03-blob-archive.png`.

## 3. Function execution log screenshot

1. Azure Portal → Function App → `Dht22Func1`.
2. Open **Functions → processTelemetry → Monitor** (or **Log stream**).
3. Start the Wokwi simulation and allow a fresh S02 message to reach IoT Hub.
4. Refresh the invocation list. Open a successful invocation and show its timestamp/status and logs.
5. If it fails, capture the real error and fix it before claiming success. Do not use the earlier failed transaction screenshot as success evidence.
6. Save as `docs/evidence/05-function-log.png`.

## 4. Live dashboard screenshot

1. Open the project dashboard using the existing `dashboard/START_DASHBOARD.command` launcher from the repository.
2. Keep Wokwi sending telemetry every 45 seconds.
3. Wait until the dashboard shows **API connected** and **Live**.
4. Show temperature, RH, absolute humidity, status colour, recent readings and the trend arrow.
5. If API or SignalR shows an error, do not claim live operation; capture the error for debugging instead.
6. Save as `docs/evidence/06-dashboard-live.png`.

## 5. C3 extension evidence

1. On the dashboard, go to **Historical absolute humidity · C3 Extension**.
2. Select a date range that includes known S02 records (for example 13–15 Dec 2026, if still available in the API).
3. Click **Load history**.
4. Wait for the readings count and line chart to appear.
5. Confirm the points are S02 records and the chart is absolute humidity in g/m³.
6. Save as `docs/evidence/09-c3-history.png`.

## 6. Cost Management screenshot

1. Azure Portal → **Cost Management + Billing**.
2. Open the Azure for Students subscription/credit view and locate **Credits** or the page showing remaining credit/balance.
3. Show the remaining credit and current period/date.
4. Do not expose billing identifiers or personal payment details.
5. Save as `docs/evidence/10-cost-management.png`.

## 7. Record the five-minute demo

Use `docs/final-demo-script.md`, which is already in the repository. Record the actual system in one continuous screen recording, maximum 5 minutes. Recommended capture order: scenario/title → Wokwi → IoT Hub + Blob → Function + Cosmos → dashboard → Logic App email → Azure Monitor email → C3 history → Cost Management → GitHub. Do not insert mock screenshots or claim a component succeeded if it did not. Upload to unlisted YouTube or Google Drive, set viewer access for the instructor, test the link in a private window, then add the real URL to README.

## 8. GitHub commit and secret audit

1. Repository: `allclassonline10-ctrl/cloud-final-2026512831`.
2. Confirm the latest commit includes the README, `firmware/`, `functions/`, `dashboard/`, `logicapp/`, and `docs/`.
3. Keep `.gitignore` exclusions for `local.settings.json`, `.env*`, `node_modules/`, `secrets.json`, private keys and certificates.
4. Never commit IoT Hub keys, SAS tokens, connection strings, Function keys, passwords or local settings.
5. The existing audit is a pattern-based review of current source and the latest 30 commit diffs. It is **not** a certified full-history scan. For that, clone the repository locally and run Gitleaks across all refs/history; if a real credential was ever committed, rotate it in Azure.
6. After adding the six missing screenshots and demo link, commit them and reopen the repository in a private browser window.

## Already supplied evidence — do not recapture

- Wokwi serial monitor output.
- Cosmos DB Data Explorer query/results with S02 records.
- Logic App successful run and actual received S02 alert email.
- Azure Monitor silent-device alert email and alert-rule configuration.

The screenshots above were supplied in chat. Copy the original images into `docs/evidence/` when preparing the final evidence ZIP; do not relabel them as missing or fabricate new captures.
