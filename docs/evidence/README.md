# Evidence status — SenseCloud S02

This index separates evidence already supplied in this conversation from evidence still requiring a genuine capture from the live Azure/Wokwi environment. Do not manufacture portal screenshots, emails, logs or video.

| Required item | Current status | Evidence / remaining action |
|---|---|---|
| 01 Wokwi serial monitor | SUPPLIED | 14 Dec 2026 10:54 PM and 11:00 PM screenshots show the ESP32/DHT22 simulation and telemetry JSON in Serial Monitor. |
| 02 IoT Hub metrics | MISSING | Capture IoT Hub Overview/Metrics showing received telemetry. |
| 03 Blob archive | MISSING in the inspected screenshot set | Capture the existing Storage Account container and at least one actual raw telemetry blob. |
| 04 Cosmos DB document | SUPPLIED | 15 Dec 2026 12:12 AM Data Explorer query shows S02 documents for `s02-2026512831`, including temperature, humidity, absHumidity and status. 14 Dec 8:14 PM Data Explorer is supplementary. |
| 05 Function log stream | MISSING | Function/App settings and an error transaction screenshot do not prove successful processing. Capture a successful `processTelemetry` invocation/log after fresh telemetry. |
| 06 Live dashboard | MISSING | Capture dashboard with API connected, SignalR Live, latest values, status colour and trend arrow. |
| 07 Logic App alert email | SUPPLIED | Gmail screenshot 14 Dec 11:29 PM shows actual email `[S02] Mushroom ALERT: 48.7 C, 51 %`. 11:27 PM run-history screenshot shows successful trigger and Send an email action. |
| 08 Azure Monitor silent-device email | SUPPLIED | Gmail screenshot 14 Dec 11:43 PM shows an Azure Monitor alert email for `S02-Silent-Device-Alert`; portal rule/action-group screenshots also supplied. |
| 09 C3 history extension | CODE PRESENT; RUNTIME PROOF MISSING | `functions/getHistory` and dashboard date-range chart exist. Run a date range and capture returned readings/chart. |
| 10 Cost Management | MISSING | Capture Azure for Students remaining credit/balance. |

## S02 reference
- Device: `s02-2026512831`; scenario: `S02`; interval: 45 seconds.
- Derived metric: absolute humidity, `absHumidity` (g/m³).
- Formula: `6.112 × exp(17.67 × T / (T + 243.5)) × RH × 2.1674 / (273.15 + T)`.
- Status bands: below 12 = `TOO DRY`; 12 to below 18 = `GOOD`; 18 or above = `SATURATED`.
- Email alert: humidity below 80%; silent-device alert: 15 minutes.
- Extension: C3 historical date-range API and chart.

## Integrity and security
Blur device keys, SAS tokens, connection strings, Function keys and personal identifiers. A configuration page is not proof of a successful run; HTTP 200 from an email action is not proof of inbox delivery; source code is not proof that an extension ran.

Capture only the missing items 02, 03, 05, 06, 09 and 10. See `FAST-TRACK-8-STEPS.md`.
