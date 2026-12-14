# Final submission checklist — SenseCloud S02

## Repository contents
- [x] Repository exists: `cloud-final-2026512831`.
- [x] Firmware, Wokwi diagram, libraries and project reference exist.
- [x] Functions exist: processTelemetry, getReadings, getHistory, broadcastReading, negotiate.
- [x] Dashboard, launcher, stop script and asset exist.
- [x] Logic App workflow definition JSON exists.
- [x] README, architecture, inventory, demo script, evidence index and C3 notes exist.
- [x] GitHub commit-history review document added.
- [x] Secret-audit record added.

## Evidence and verification — supplied by the user
- [x] 01 Wokwi Serial Monitor.
- [x] 02 IoT Hub Metrics.
- [x] 03 Blob Storage raw telemetry archive.
- [x] 04 Cosmos DB S02 documents.
- [x] 05 Successful processTelemetry invocation/log evidence.
- [x] 06 Live dashboard with API/SignalR status, readings and chart.
- [x] 07 Logic App alert email and run history.
- [x] 08 Azure Monitor silent-device alert email.
- [x] 09 C3 historical date-range chart.
- [x] 10 Azure Cost Management remaining-credit evidence.
- [x] Professor test vector 18°C / 90% → 13.82 g/m³, GOOD, with Cosmos DB proof.
- [x] Professor test vector 15°C / 60% → 7.69 g/m³, TOO DRY, with Cosmos DB proof.
- [x] Azure resource tier, region and required-tag verification material.
- [x] Secret-scan / Gitleaks-related verification material supplied.

## Final remaining action
- [ ] Record a genuine demo video of no more than 5 minutes, upload it, and add the share link to the submission.

## Submission
- [ ] Add/confirm the final video link in Google Classroom.
- [ ] Submit the repository, video and evidence links in Google Classroom and verify the submission receipt.

See `docs/evidence/README.md`, `docs/final-demo-script.md` and `docs/secret-audit.md`.
