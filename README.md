# SenseCloud — Scenario S02

**Student ID:** 2026512831  
**Customer:** Oyster Mushroom Farm  
**Device ID:** `s02-2026512831`  
**Scenario:** `S02`  
**Telemetry interval:** 45 seconds  
**Required repository name:** `cloud-final-2026512831`

## Required architecture
ESP32-S3 + DHT22 (Wokwi) → MQTT/TLS → Azure IoT Hub → Blob raw archive and Event Hub-triggered Azure Function → Cosmos DB → HTTP API/CORS + Azure SignalR → live dashboard. Event Grid routes the humidity event to a Logic App email alert. Azure Monitor must alert when the device is silent for 15 minutes.

## S02 metric
Absolute humidity is stored as `absHumidity` in g/m³, rounded to two decimal places. Status bands:
- `TOO DRY`: below 12 g/m³
- `GOOD`: 12 to below 18 g/m³
- `SATURATED`: 18 g/m³ or higher

Humidity email alert threshold: relative humidity below 80%.

## Selected extension
C3 — historical readings API and date-range absolute-humidity chart.

## Repository layout
- `firmware/` — Wokwi ESP32-S3 + DHT22 project
- `functions/processTelemetry/` — telemetry processing
- `functions/getReadings/` — latest readings API
- `functions/getHistory/` — C3 historical API
- `functions/negotiate/` — SignalR negotiation
- `functions/broadcastReading/` — Cosmos DB change-feed broadcast
- `dashboard/` — web dashboard
- `logicapp/` — Logic App workflow export (not yet supplied)
- `docs/evidence/` — required evidence screenshots (not yet supplied)

## Security
Never commit IoT Hub device keys, SAS tokens, connection strings, API keys, `local.settings.json`, or other credentials. Use placeholders in source and configure secrets locally/Azure App Settings. Rotate any credential that was previously exposed in a shared project or chat.

## Evidence and submission checklist
- [ ] Architecture diagram
- [ ] Azure resource inventory
- [ ] Absolute-humidity formula, status bands and test vectors
- [ ] C3 extension explanation
- [ ] Three problems encountered and their solutions
- [ ] 10 evidence screenshots
- [ ] Demo video no longer than 5 minutes
- [ ] LMS submission of repository URL and required artifacts

## Current verification (based on material supplied in this chat)
- [x] Wokwi serial output shows successful IoT Hub connection and S02 telemetry for the expected device ID.
- [x] Two telemetry messages were observed with approximately 45 seconds between them.
- [x] Local dashboard screenshot shows API connected, SignalR live, readings, status, and C3 history chart.
- [ ] Persistent MQTT connection behavior has not been conclusively verified; serial output showed a new connect message before the second send.
- [ ] Blob raw archive has not been verified.
- [ ] Event Grid → Logic App email workflow and humidity-below-80 trigger have not been verified from run history.
- [ ] 15-minute silent-device Azure Monitor alert has not been verified.
- [ ] Dashboard source assets and launch scripts still need to be committed alongside `dashboard/index.html`.
- [ ] Logic App workflow export, architecture diagram, Azure inventory, evidence screenshots, and demo video still need to be added.

## Important
Do not describe unchecked items as completed. Use Azure Portal run history, Blob container contents, Monitor alert history, and captured evidence to verify each item before submission.
