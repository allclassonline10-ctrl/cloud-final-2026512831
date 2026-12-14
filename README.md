# SenseCloud — Scenario S02

**Customer:** Oyster Mushroom Farm  
**Device ID:** `s02-2026512831`  
**Scenario:** `S02`  
**Telemetry interval:** 45 seconds

## Project components
- `firmware/sketch.ino` — ESP32-S3 + DHT22 telemetry firmware.
- `functions/processTelemetry/` — IoT Hub Event Hub trigger, S02 validation, absolute-humidity calculation, status classification, and Cosmos DB write.
- `functions/getReadings/` — latest readings HTTP API.
- `functions/getHistory/` — C3 historical readings HTTP API.
- `functions/negotiate/` — Azure SignalR negotiation.
- `functions/broadcastReading/` — Cosmos DB change-feed SignalR broadcast.
- `host.json` — Azure Functions host configuration.

## S02 derived metric
Absolute humidity is calculated in g/m³ and rounded to two decimal places. Status bands:
- Below 12: `TOO DRY`
- 12 to below 18: `GOOD`
- 18 or above: `SATURATED`

## Configuration and security
Configure Azure connection values in Function App application settings. Never commit device keys, connection strings, SAS tokens, `local.settings.json`, or other secrets. The firmware copy in this repository uses a placeholder for `DEVICE_KEY`; insert the active IoT Hub device primary key locally in Wokwi.

## Validation status
Wokwi serial output supplied for review shows a successful IoT Hub connection and telemetry messages for device `s02-2026512831`, scenario `S02`, with the expected 45-second interval. Blob archive routing, Logic App email alert, dashboard assets, and final end-to-end evidence remain to be verified.
