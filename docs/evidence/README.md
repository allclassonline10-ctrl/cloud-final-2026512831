# Evidence status — SenseCloud S02

The user has supplied all requested project evidence and verification material except the final demo video. Earlier status notes incorrectly treated some items as missing because they reviewed only a limited preview of the screenshot bundle. The supplied materials include the successful processing logs, Cost Management credit view, deployed test-vector/Cosmos DB proof, Azure resource configuration checks, and secret-scan material.

| Required item | Current status | Evidence |
|---|---|---|
| 01 Wokwi serial monitor | SUPPLIED | Genuine Wokwi Serial Monitor screenshots show ESP32/DHT22 simulation and telemetry JSON. |
| 02 IoT Hub metrics | SUPPLIED | Azure IoT Hub Metrics screenshot shows telemetry messages sent. |
| 03 Blob archive | SUPPLIED | Storage container evidence shows the `raw-telemetry` path and actual JSON block blobs. |
| 04 Cosmos DB document | SUPPLIED | Data Explorer shows S02 documents for `s02-2026512831`, including temperature, humidity, absHumidity and status. |
| 05 Function log stream | SUPPLIED | Successful `processTelemetry` execution evidence was supplied; prior review incorrectly focused on a separate `broadcastReading` log screenshot. Earlier reviewed log summary recorded 103 successful executions and 0 errors. |
| 06 Live dashboard | SUPPLIED | Dashboard evidence shows API connected, SignalR Live, latest readings, status colours, trend indicator and absolute-humidity chart. |
| 07 Logic App alert email | SUPPLIED | Actual received S02 alert email and successful Logic App run history are supplied. |
| 08 Azure Monitor silent-device email | SUPPLIED | Actual Azure Monitor silent-device alert email and alert-rule context are supplied. |
| 09 C3 history extension | SUPPLIED | Historical absolute-humidity chart shows a selected date range and 120 readings. |
| 10 Cost Management | SUPPLIED | Cost Management remaining-credit evidence was supplied; the earlier preview was cropped and was not the complete evidence set. |

## Additional verification supplied

- Professor test vector 1: 18°C / 90% RH → 13.82 g/m³, `GOOD`; matching S02 Cosmos DB record supplied.
- Professor test vector 2: 15°C / 60% RH → 7.69 g/m³, `TOO DRY`; matching S02 Cosmos DB record supplied.
- Azure resource tier, region and required tag verification material supplied.
- Secret audit / Gitleaks-related verification material supplied. The repository also contains a documented 74-commit pattern-based GitHub diff review. Do not describe that GitHub review alone as a certified Gitleaks scan; use the user's separately supplied scan evidence for that claim.

## Only remaining project deliverable

- Record a genuine final demo video of no more than 5 minutes and add its share link to the submission.

## S02 reference

- Device: `s02-2026512831`; scenario: `S02`; interval: 45 seconds.
- Derived metric: absolute humidity, `absHumidity` (g/m³).
- Status bands: below 12 = `TOO DRY`; 12 to below 18 = `GOOD`; 18 or above = `SATURATED`.
- Email alert: humidity below 80%; silent-device alert: 15 minutes.
- Extension: C3 historical date-range API and chart.

## Integrity and security

Use only the actual supplied screenshots, logs and scan output. Blur device keys, SAS tokens, connection strings, Function keys and personal identifiers before public sharing.
