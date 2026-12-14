# Final submission checklist — SenseCloud S02

## Repository contents
- [x] Repository exists: `cloud-final-2026512831`.
- [x] Firmware, Wokwi diagram, libraries and project reference exist.
- [x] Functions exist: processTelemetry, getReadings, getHistory, broadcastReading, negotiate.
- [x] Dashboard, launcher, stop script and asset exist.
- [x] Logic App workflow definition JSON exists.
- [x] README, architecture, inventory, demo script, evidence index and C3 notes exist.

## Evidence
- [x] 01 Wokwi Serial Monitor — genuine serial output supplied in chat.
- [ ] 02 IoT Hub Metrics — capture needed.
- [ ] 03 Blob Storage archive — capture needed.
- [x] 04 Cosmos DB Data Explorer — genuine S02 records supplied in chat.
- [ ] 05 Function log stream — successful processTelemetry invocation capture needed.
- [ ] 06 Live dashboard — API/SignalR, status colour and trend arrow capture needed.
- [x] 07 Logic App alert email — actual received S02 email supplied; subject `[S02] Mushroom ALERT: 48.7 C, 51 %`.
- [x] 08 Azure Monitor silent-device email — actual alert email supplied; rule configuration also shown.
- [ ] 09 C3 history extension — code exists; successful date-range chart capture needed.
- [ ] 10 Cost Management — remaining Azure credit capture needed.

## Remaining actions
- [ ] Run both professor test vectors through the deployed Function and retain Cosmos DB proof; arithmetic-only verification is not deployed proof.
- [ ] Verify all Azure resource tiers, regions and tags in Portal; do not infer missing values.
- [ ] Record a genuine demo video of no more than 5 minutes.
- [ ] Add the six missing evidence screenshots and demo link to the repository.
- [ ] Complete a full-history secret scan across all Git refs; the current audit is pattern-based and not certified.
- [ ] Submit repository/video/evidence links in Google Classroom and verify the submitted assignment.

See `docs/evidence/FAST-TRACK-8-STEPS.md`.
