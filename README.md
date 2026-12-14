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

The diagram describes the deployed design. Refer to the evidence index for the exact runtime proof currently available.

## Azure resource inventory

Fill in exact Azure resource names, tiers and regions from the Azure Portal before submission. Do not guess these values.

| Resource | Name | Tier / plan | Region | Required tags |
|---|---|---|---|---|
| IoT Hub | `nazmul-iot87` | Verify in Portal | Verify in Portal | `course=cloud-final`, `scenario=S02` |
| Storage account | `nazmuliot87` | Verify in Portal | Verify in Portal | `course=cloud-final`, `scenario=S02` |
| Cosmos DB account | `nazmul87-cosmos-db` | Verify in Portal | Verify in Portal | `course=cloud-final`, `scenario=S02` |
| Function App | `Dht22Func1` | Y1: 0 (from supplied Portal view) | Korea Central | Tags shown: course, scenario |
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

Both values have been independently recalculated from the scenario formula. This is not yet proof that both vectors were run through the deployed Azure Function; retain deployed Cosmos DB documents for that proof.

## Selected extension: C3 — History API and chart

The `getHistory` HTTP Function queries Cosmos DB for readings within a requested time range. The dashboard displays historical `absHumidity` values as a line chart and lets the user select the range.

## Verification status — 15 December 2026

**Supplied screenshot/runtime evidence available:**
- Wokwi Serial Monitor shows the ESP32/DHT22 simulation and telemetry JSON.
- IoT Hub Metrics shows telemetry messages sent, with a visible total of 56.
- Blob Storage `raw-telemetry` path shows actual `07.json` and `08.json` blobs (494 B each).
- Cosmos DB Data Explorer shows S02 documents for device `s02-2026512831`, including temperature, humidity, absHumidity and status.
- Live dashboard shows API connected, SignalR Live, current readings, status colours, trend indicator and the absolute-humidity trend chart.
- C3 Historical absolute humidity chart shows a selected date range and 120 readings.
- A Logic App run completed successfully; the Outlook Send an email (V2) action returned HTTP status 200 and the actual S02 alert email was received.
- Actual Azure Monitor silent-device alert email and alert-rule context were supplied.

**Still incomplete:**
- Function log screenshot: supplied Log Stream shows `broadcastReading` and Cosmos DB/SignalR activity, but does not prove a successful `processTelemetry` invocation. Capture that exact successful invocation after fresh telemetry.
- Cost Management screenshot: supplied Overview is cut off; the Credits remaining amount/date is not visible. Capture the full card.
- Run both professor test vectors through the deployed Function and capture the resulting Cosmos DB documents.
- Verify exact Azure resource tiers, regions and tags in the Portal.
- Record a genuine demo video (maximum 5 minutes) and add its tested share link.
- Complete a local Gitleaks scan across all refs. The documented GitHub diff review covered all 74 commits returned by repository-scoped search, but is not a certified full-history Gitleaks scan.
- Add individual evidence images to `docs/evidence/` if the instructor requires them in GitHub; the supplied screenshots are currently bundled in the downloadable evidence ZIP.

## Problems encountered and solutions

Only include problems that genuinely occurred and were fixed. Record the exact cause, change and proof for at least three issues before Google Classroom submission. Do not invent fixes. One confirmed issue from the current evidence is that the Azure Monitor alert rule needed an update; the portal confirmed the update succeeded on 14 December 2026. Add the exact prior misconfiguration and correction after checking the alert's Activity Log.

## Security

Never commit IoT Hub device keys, SAS tokens, connection strings, Function keys, API keys, `local.settings.json`, or other credentials. Keep secrets in local settings or Azure App Settings. Blur keys, tokens, connection strings, Function keys and personal identifiers in screenshots. Rotate any credential that was exposed publicly.

The current audit record and commit-history evidence are in:
- [Repository secret-audit record](docs/secret-audit.md)
- [GitHub commit-history audit](docs/commit-history-audit.md)

## Submission checklist

- [x] Required top-level folders and Function source files are present.
- [x] README, architecture diagram, S02 formula/status bands and C3 description are present.
- [x] Repository renamed to `cloud-final-2026512831`.
- [x] Supplied Logic App workflow definition is committed.
- [x] Dashboard server and macOS launch/stop scripts are committed.
- [x] Original `dashboard/assets/oyster-mushroom-bg.jpg` background image is committed.
- [x] Evidence index reconciled with supplied screenshots.
- [x] GitHub commit-history review and expanded secret-audit record committed.
- [ ] Capture successful `processTelemetry` log and full Cost Management remaining-credit view.
- [ ] Run both deployed test vectors and verify exact Azure resource inventory.
- [ ] Record and link the real five-minute demo video.
- [ ] Run Gitleaks against a full local clone and all refs.
- [ ] Submit repository/video/evidence links through Google Classroom.

**Submission status:** project documentation and evidence index are updated, but the project is not yet ready to claim as fully submitted. Complete the remaining runtime proof, demo video, full local secret scan and Google Classroom hand-in.
