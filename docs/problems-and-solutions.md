# Problems and Solutions — Complete from actual project history

Professor requires three problems encountered and their solutions. Only include problems that actually occurred and were resolved. The following are evidence-backed observations from the current work; add the precise fix only after confirming it in source/history.

1. **Wokwi device authentication key was regenerated.** The firmware was updated with the new device primary key and the serial monitor subsequently showed an Azure IoT Hub connection. Keep the active key out of GitHub and rotate it if it was exposed.
2. **MQTT reconnect behavior needs investigation.** Serial output showed a new “Connecting to Azure IoT Hub” message before the second telemetry send. Inspect disconnect/error logs and verify whether the connection remains persistent; do not claim this is fixed yet.
3. **Dashboard local-origin requirement.** The supplied dashboard package uses `http://localhost:8000/`; keep the server on that origin so the Function App CORS configuration continues to match.

Replace or refine these entries with the exact cause, code/configuration change, and verification evidence from your actual work. Do not invent a resolution.
