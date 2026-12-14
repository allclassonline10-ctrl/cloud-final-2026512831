# SENSECLOUD S02 — 5-minute demo recording plan

Record the real running system. Keep the video at or below 5 minutes as required by the course brief. Do not edit in simulated success messages or substitute configuration pages for proof of a successful run.

## Before recording

- Open the Wokwi project: https://wokwi.com/projects/475846696906627073
- Open Azure Portal in advance: IoT Hub, Blob Storage, Cosmos DB Data Explorer, Function App, Logic App Run history, Azure Monitor alert, and Cost Management.
- Open the dashboard using the supplied dashboard launcher and confirm the API/live indicators.
- Have the real received alert email open.
- Ensure all connection strings, device keys, SAS tokens, Function keys, and personal account details are hidden.
- If MQTT disconnects during the recording, do not claim the connection is persistent. Show the genuine successful send and disclose the observed limitation briefly.

## Recording timeline

| Time | Show | Narration |
|---|---|---|
| 0:00–0:25 | Project title, S02 scenario card, device ID | “This is SenseCloud, an oyster mushroom farm monitoring system for Scenario S02.” |
| 0:25–0:55 | Wokwi ESP32-S3 + DHT22 and Serial Monitor | “The ESP32-S3 reads temperature and relative humidity and sends JSON telemetry to Azure IoT Hub every 45 seconds.” |
| 0:55–1:20 | IoT Hub messages/metrics and Blob archive | “IoT Hub receives the telemetry. A message route archives raw readings in Blob Storage.” |
| 1:20–1:55 | processTelemetry Function and Cosmos DB document | “The processing Function validates S02 data, calculates absolute humidity, assigns the status and saves the reading in Cosmos DB.” |
| 1:55–2:30 | Dashboard with status colour and trend arrow | “The dashboard loads readings from the HTTP API and receives live updates through Azure SignalR. The trend arrow compares absolute humidity with the previous reading.” |
| 2:30–3:05 | Logic App run and received alert email | “When relative humidity is below 80 percent, Event Grid triggers the Logic App email workflow.” Show the actual email and exact subject. |
| 3:05–3:25 | Azure Monitor alert rule and actual received silent-device email | “Azure Monitor checks for the 15-minute silent-device condition.” Show the actual email if received. |
| 3:25–4:15 | C3 History API/chart with a selected date range | “The C3 extension queries historical readings from Cosmos DB for the selected range and plots absolute humidity.” |
| 4:15–4:40 | Cost Management credit/budget view | “This is the Azure for Students cost and credit view.” |
| 4:40–5:00 | Repository README and folder structure | “The repository contains the firmware, Functions, dashboard, architecture, evidence and project documentation.” |

## Recording integrity

Only show a step if it works at recording time. If a required component is not available, leave it out of the claimed-success narration and record the limitation honestly. The instructor may test a third temperature/humidity vector live, so be prepared to explain the formula and status thresholds.
