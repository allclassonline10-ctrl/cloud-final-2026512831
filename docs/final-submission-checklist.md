# Final submission checklist — SenseCloud S02

## Repository contents
- [x] Repository exists: `cloud-final-2026512831`.
- [x] Firmware, Wokwi diagram, libraries and project reference exist.
- [x] Functions exist: processTelemetry, getReadings, getHistory, broadcastReading, negotiate.
- [x] Dashboard, launcher, stop script and asset exist.
- [x] Logic App workflow definition JSON exists.
- [x] README, architecture, inventory, demo script, evidence index and C3 notes exist.
- [x] GitHub commit-history review document added.
- [x] Secret-audit record expanded to cover all 74 commits returned by repository-scoped commit search.

## Evidence
- [x] 01 Wokwi Serial Monitor — genuine serial output supplied.
- [x] 02 IoT Hub Metrics — telemetry metric screenshot shows total 56.
- [x] 03 Blob Storage archive — raw telemetry folder shows actual 07.json and 08.json blobs.
- [x] 04 Cosmos DB Data Explorer — genuine S02 records supplied.
- [ ] 05 Function log stream — successful processTelemetry invocation capture still needed; current log image shows broadcastReading, not processTelemetry.
- [x] 06 Live dashboard — API/SignalR connected, latest values, status colours, trend indicator and trend chart shown.
- [x] 07 Logic App alert email — actual received S02 email supplied.
- [x] 08 Azure Monitor silent-device email — actual alert email supplied.
- [x] 09 C3 history extension — date-range chart shown with 120 readings.
- [ ] 10 Cost Management — screenshot must clearly show the Credits remaining card and amount; current capture is cropped.

## Remaining actions
- [ ] Run both professor test vectors through the deployed Function and retain Cosmos DB proof.
- [ ] Verify all Azure resource tiers, regions and tags in Portal.
- [ ] Record a genuine demo video of no more than 5 minutes.
- [ ] Capture 05 successful processTelemetry log and 10 full remaining-credit view.
- [ ] Add individual evidence images to the repository if required; they are currently in the supplied evidence ZIP.
- [ ] Run Gitleaks locally against a full clone and all refs; current GitHub commit-diff review is not a certified full-history scan.
- [ ] Submit repository/video/evidence links in Google Classroom and verify the submitted assignment.

See `docs/evidence/README.md`, `docs/final-demo-script.md` and `docs/secret-audit.md`.
