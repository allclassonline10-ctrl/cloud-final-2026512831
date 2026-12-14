# SenseCloud S02 — Architecture

```mermaid
flowchart LR
  D[Wokwi ESP32-S3 + DHT22] -->|MQTT over TLS, every 45 s| I[Azure IoT Hub]
  I -->|Message route| B[Azure Blob Storage archive]
  I -->|Built-in Event Hub endpoint| F[Azure Function: processTelemetry]
  F -->|Calculated S02 telemetry| C[(Azure Cosmos DB)]
  C --> R[HTTP Function: getReadings]
  C --> H[HTTP Function: getHistory — C3]
  C -->|Change feed| S[Azure Function: broadcastReading]
  N[negotiate Function] --> SG[Azure SignalR]
  S --> SG
  R --> UI[Dashboard]
  H --> UI
  SG --> UI
  I -->|Event Grid route / humidity condition| L[Logic App email alert]
  M[Azure Monitor: silent device alert] -. monitors .-> I
```

## S02 processing
The telemetry processor validates the S02 scenario, calculates absolute humidity, rounds to two decimal places, assigns the required status, and writes the result to Cosmos DB.

## Important verification note
This diagram describes the required target architecture. It is not proof that every Azure route or alert is currently deployed and working. Verify Blob output, Logic App run history, and Monitor alert history in the Azure Portal before marking those components complete.
