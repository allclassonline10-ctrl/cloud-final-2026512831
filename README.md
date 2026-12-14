# SenseCloud — Scenario S02

**Student:** Hoque MD Nazmul  
**Student ID:** 2026512831  
**Scenario:** S02 — Oyster Mushroom Farm  
**Device ID:** `s02-2026512831`  
**Telemetry interval:** 45 seconds  
**Required repository name:** `cloud-final-2026512831`

## Project overview

SenseCloud monitors temperature and relative humidity in an oyster mushroom fruiting room. The ESP32-S3 with DHT22 sends JSON telemetry through MQTT/TLS to Azure IoT Hub. IoT Hub routes raw messages to Blob Storage and its built-in events endpoint triggers the processing Function. The Function derives absolute humidity, assigns a status, and stores each reading in Cosmos DB. HTTP Functions expose current and historical readings; Azure SignalR updates the dashboard live.

Alerts:
- Event Grid advanced filter: `data.body.humidity` NumberLessThan `80`, routed to the Logic App email workflow.
- Azure Monitor silent-device rule: telemetry message count less than 1 over a 15-minute lookback, checked every minute; the email action group is attached.

## Architecture and data flow

```mermaid
flowchart LR
  D[Wokwi ESP32-S3 + DHT22] -->|MQTT/TLS, every 45 s| I[Azure IoT Hub]
  I -->|Raw message route| B[Azure Blob Storage]
  I -->|Built-in events endpoint| F[processTelemetry Function]
  F -->|Derived telemetry| C[(Azure Cosmos DB)]
  C --> R[getReadings HTTP Function]
  C --> H[getHistory HTTP Function — C3]
  C -->|Change feed| S[broadcastReading Function]
  N[negotiate Function] --> SG[Azure SignalR]
  S --> SG
  R --> UI[Dashboard]
  H --> UI
  SG --> UI
  I -->|Device Telemetry Event Grid| E[Event Grid]
  E -->|humidity < 80%| L[Logic App]
  L --> M[Outlook email]
  AM[Azure Monitor silent-device alert] -. monitors .-> I
  AM --> AG[Email Action Group]
```

The diagram describes the deployed design. Refer to the evidence folder and verification notes below for what has actually been demonstrated.

## Azure resource inventory

Fill in the exact Azure resource names, tiers and regions from the Azure Portal before submission. Do not guess these values.

| Resource | Name | Tier / plan | Region | Required tags |
|---|---|---|---|---|
| IoT Hub | `nazmul-iot87` | Verify in Portal | Verify in Portal | `course=cloud-final`, `scenario=S02` |
| Storage account | `nazmuliot87` | Verify in Portal | Verify in Portal | `course=cloud-final`, `scenario=S02` |
| Cosmos DB account | `nazmul87-cosmos-db` | Verify in Portal | Verify in Portal | `course=cloud-final`, `scenario=S02` |
| Function App | Verify in Portal | Verify in Portal | Verify in Portal | `course=cloud-final`, `scenario=S02` |
| SignalR Service | Verify in Portal | Verify in Portal | Verify in Portal | `course=cloud-final`, `scenario=S02` |
| Logic App | `hot-temp-alert` | Consumption / verify | Korea Central / verify | `course=cloud-final`, `scenario=S02` |
| Azure Monitor alert | `S02-Silent-Device-Alert` | Metric alert | Global | `course=cloud-final`, `scenario=S02` |

## S02 metric, status and test vectors

The derived metric is absolute humidity, stored in Cosmos DB as `absHumidity` in g/m³ and rounded to two decimal places:

```
absHumidity =
(6.112 × exp((17.67 × T) / (T + 243.5)) × RH × 2.1674)
 / (273.15 + T)
```

Here, T is temperature in °C and RH is relative humidity in percent.

| Absolute humidity | Status |
|---|---|
| Below 12 g/m³ | `TOO DRY` |
| 12 to below 18 g/m³ | `GOOD` |
| 18 g/m³ or higher | `SATURATED` |

Professor-provided test vectors:

| Temperature | Relative humidity | Expected absolute humidity | Expected status |
|---:|---:|---:|---|
| 18°C | 90% | 13.82 g/m³ | GOOD |
| 15°C | 60% | 7.69 g/m³ | TOO DRY |

Run both vectors against the deployed Function and capture the resulting Cosmos DB documents before marking the test as passed.

## Selected extension: C3 — History API and chart

The `getHistory` HTTP Function queries Cosmos DB for readings within a requested time range. The dashboard displays the historical `absHumidity` values as a line chart and lets the user select the range. This was selected because it makes it possible to review humidity trends over time rather than relying only on the latest reading.

## Verification status (14 December 2026)

**Verified from the screenshots and run output supplied for this project:**
- Cosmos DB Data Explorer contains S02 documents for device `s02-2026512831`, including `temperature`, `humidity`, `absHumidity`, `status`, `humidityAlert`, and timestamps.
- A Logic App run completed successfully. The Outlook Send an email (V2) action returned HTTP status 200 for the S02 alert message.
- Event Grid subscription `hot-temp-to-logicapp` is configured for Device Telemetry events with advanced filter `data.body.humidity` NumberLessThan `80`.
- Azure Monitor alert rule `S02-Silent-Device-Alert` was successfully updated. It checks telemetry messages sent less than 1 over a 15-minute lookback, every minute, and has the `S02-Silent-Device-Email` action group attached.
- Blob Storage container list and raw telemetry folder contents were shown in the supplied Azure Portal screenshots.

**Still needs genuine evidence / final verification:**
- Wokwi Serial Monitor screenshot showing actual telemetry sends and connection state.
- IoT Hub Overview or Metrics screenshot showing messages received.
- Blob archive screenshot saved in `docs/evidence/`.
- Function log stream screenshot showing `processTelemetry` running.
- Dashboard screenshot showing live data, status colour and the S02 trend-arrow widget.
- Actual Azure Monitor silent-device alert email received.
- C3 extension screenshot showing the historical date-range chart working.
- Cost Management screenshot showing remaining credit.
- Both professor-provided test vectors executed against the deployed Function and confirmed in Cosmos DB.
- Exact resource tiers, regions and tags checked against the Azure Portal.
- Demo video (maximum 5 minutes) uploaded to unlisted YouTube or Google Drive and linked below.

**Already evidenced in this conversation:** a successful Logic App run (HTTP trigger and Outlook action succeeded), the received S02 alert email, and Gmail Show original results (SPF PASS, DKIM PASS, DMARC FAIL). The screenshot image files themselves still need to be added to `docs/evidence/`.

**Demo video:** _Add the real share link here after uploading and testing it in a private browser window._

## Problems encountered and solutions

Only include problems that genuinely occurred and were fixed. Record the exact cause, change and proof for at least three issues before Google Classroom submission. Do not invent fixes. One confirmed issue from the current evidence is that the Azure Monitor alert rule needed an update; the portal confirmed the update succeeded on 14 December 2026. Add the exact prior misconfiguration and correction after checking the alert's Activity Log.

## Security

Never commit IoT Hub device keys, SAS tokens, connection strings, Function keys, API keys, `local.settings.json`, or other credentials. Keep secrets in local settings or Azure App Settings. Blur keys, tokens, connection strings and sensitive identifiers in screenshots. Rotate any credential that was exposed publicly.

## Submission checklist

- [x] Required top-level folders and Function source files are present.
- [x] README, architecture diagram, S02 formula/status bands and C3 description are present.
- [x] Repository renamed to `cloud-final-2026512831`.
- [x] Add the supplied Logic App workflow definition at `logicapp/workflow-definition.json` (HTTP request trigger + Outlook email action; Event Grid filter and successful run still need separate evidence).
- [x] Add dashboard server and macOS launch/stop scripts from the supplied dashboard package.
- [x] Add the original `dashboard/assets/oyster-mushroom-bg.jpg` background image (verified in the repository and loaded by the running dashboard).
- [ ] Add the remaining genuine evidence screenshots listed in `docs/evidence/README.md` (the Logic App received-email evidence has been shown in chat; original image file still needs to be added).
- [ ] Add resource inventory values, exact three resolved problems, and a working demo-video link.
- [ ] Verify both test vectors against deployed Azure, verify the email subject format, and complete a full-history secret scan.
- [ ] Submit the correctly named repository URL and required artifacts through Google Classroom.

## Final submission preparation

The final submission checklist and five-minute recording plan are maintained separately:

- [Final submission readiness checklist](docs/final-submission-checklist.md)
- [Five-minute demo recording plan](docs/final-demo-script.md)
- [S02 formula and test-vector calculations](docs/s02-test-vectors.md)
- [Required evidence list](docs/evidence/README.md)
- [Google Classroom fast-track evidence guide](docs/google-classroom-fast-track.md)
- [Azure resource inventory](docs/azure-resource-inventory.md)
- [Repository secret-audit record](docs/secret-audit.md)

The two S02 expected values have been independently recalculated from the scenario formula (18°C / 90% RH = 13.82 g/m³, GOOD; 15°C / 60% RH = 7.69 g/m³, TOO DRY). This mathematical check is not a substitute for running both vectors through the deployed Azure Function and capturing the Cosmos DB results.

**Submission status:** the repository structure and documentation are prepared, but the project is not yet ready to claim as fully submitted. The supplied Logic App workflow definition is committed. Remaining work includes evidence image files, deployed test-vector proof, exact Azure resource inventory details, the silent-device alert email, a working demo-video link, and a full-history secret scan. Complete those items before Google Classroom submission.
