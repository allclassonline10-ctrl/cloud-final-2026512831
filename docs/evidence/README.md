# Evidence status — SenseCloud S02

This index records what is actually visible in the supplied screenshots and what still needs a genuine capture. The saved evidence ZIP contains the supplied screenshots; the images have not all been committed individually under this repository's `docs/evidence/` directory. Do not manufacture portal screenshots, emails, logs or video.

| Required item | Current status | Evidence / remaining action |
|---|---|---|
| 01 Wokwi serial monitor | SUPPLIED | Genuine Wokwi Serial Monitor screenshots show the ESP32/DHT22 simulation and telemetry JSON. |
| 02 IoT Hub metrics | SUPPLIED | Azure IoT Hub Metrics screenshot shows telemetry messages sent with a visible total of 56. |
| 03 Blob archive | SUPPLIED | Storage container screenshot shows the `raw-telemetry` path and actual `07.json` and `08.json` block blobs (494 B each). |
| 04 Cosmos DB document | SUPPLIED | Data Explorer screenshot shows S02 documents for `s02-2026512831`, including temperature, humidity, absHumidity and status. |
| 05 Function log stream | INCOMPLETE | The supplied Function App Log Stream shows `broadcastReading` and Cosmos DB/SignalR activity, but does not prove a successful `processTelemetry` invocation. Capture the successful `processTelemetry` invocation after sending fresh telemetry. |
| 06 Live dashboard | SUPPLIED | Dashboard screenshot shows API connected, Live, latest readings, status colours, trend indicator and absolute-humidity trend chart. |
| 07 Logic App alert email | SUPPLIED | Actual received S02 alert email and successful Logic App run history are present in the evidence bundle. |
| 08 Azure Monitor silent-device email | SUPPLIED | Actual Azure Monitor silent-device alert email and alert-rule context are present in the evidence bundle. |
| 09 C3 history extension | SUPPLIED | Dashboard screenshot shows the C3 Historical absolute humidity chart with a selected date range and 120 readings. |
| 10 Cost Management | INCOMPLETE | Supplied Cost Management Overview screenshot is cut off at the bottom; the Credits remaining card is not visible. Capture the full remaining-credit amount and date. |

## Other final verification still required

- Run both professor-provided test vectors through the deployed Function and capture matching Cosmos DB documents (arithmetic-only verification is not deployed proof).
- Verify exact Azure resource tiers, regions and tags in the Portal; do not guess missing values.
- Record a genuine demo video of no more than 5 minutes.
- Add the six supplied screenshot files and the final two missing screenshots to the repository's `docs/evidence/` folder if the instructor expects the individual files in GitHub.
- Complete a full local Gitleaks scan over all refs. The 74-commit GitHub diff review is documented, but is not a certified Gitleaks scan.
- Submit the repository, video and evidence links through Google Classroom.

## S02 reference

- Device: `s02-2026512831`; scenario: `S02`; interval: 45 seconds.
- Derived metric: absolute humidity, `absHumidity` (g/m³).
- Status bands: below 12 = `TOO DRY`; 12 to below 18 = `GOOD`; 18 or above = `SATURATED`.
- Email alert: humidity below 80%; silent-device alert: 15 minutes.
- Extension: C3 historical date-range API and chart.

## Integrity and security

A configuration page is not proof of a successful run; HTTP 200 from an email action is not proof of inbox delivery; source code is not proof that an extension ran. Blur device keys, SAS tokens, connection strings, Function keys and personal identifiers.
