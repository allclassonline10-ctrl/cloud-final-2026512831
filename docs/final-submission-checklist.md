# Final submission checklist — SenseCloud S02

This checklist follows the Cloud Computing Final Project brief. Check an item only after the real artifact or test has been completed.

## Repository structure

- [x] Repository exists with required name: `cloud-final-2026512831`.
- [x] `firmware/sketch.ino`, `firmware/diagram.json`, library list and Wokwi project reference exist.
- [x] Function source and `function.json` files exist for processTelemetry, getReadings, getHistory, broadcastReading and negotiate.
- [x] Dashboard HTML, local server launcher, stop script and background asset exist.
- [x] `.gitignore` excludes local settings, environment files, node_modules and common private-key/certificate files.
- [x] README and architecture documentation exist.
- [x] Add the supplied Logic App workflow definition to `logicapp/workflow-definition.json` (HTTP trigger + Outlook email action; Event Grid filter and successful email still require separate proof).
- [ ] Add genuine evidence screenshots to `docs/evidence/`.
- [ ] Add the working demo-video URL to README.

## Scenario S02

- [x] Device ID in project documentation: `s02-2026512831`.
- [x] Scenario field: `S02`.
- [x] Required interval documented: 45 seconds.
- [x] Absolute-humidity formula and status bands documented.
- [x] Both expected test-vector results independently recalculated: 13.82 GOOD and 7.69 TOO DRY.
- [ ] Execute both test vectors against the deployed Azure Function and save Cosmos DB evidence.
- [ ] Demonstrate the status colour and trend-arrow widget in the live dashboard.

## Required evidence — 10 screenshots

- [ ] 01 — Wokwi serial monitor showing genuine telemetry sends.
- [ ] 02 — IoT Hub Overview/Metrics showing messages received.
- [ ] 03 — Blob Storage container showing archived raw telemetry.
- [ ] 04 — Cosmos DB Data Explorer showing an S02 document with absHumidity and status.
- [ ] 05 — Function log stream showing processTelemetry executing.
- [ ] 06 — Dashboard showing live data, status colour and S02 trend-arrow widget.
- [x] 07 — Actual received Logic App email captured: `[S02] Mushroom ALERT: 48.7 C, 51 %`, device `s02-2026512831`, KST `2026-12-14 23:02:25`. Gmail Show original checked: SPF PASS, DKIM PASS (outlook.com), DMARC FAIL. Email delivered, but sender-domain alignment remains a known issue to disclose/fix before final hand-in.
- [ ] 08 — Actual received Azure Monitor silent-device alert email.
- [ ] 09 — C3 history API and chart working for a selected date range.
- [ ] 10 — Cost Management showing remaining Azure credit.

## README information still requiring portal/user confirmation

- [ ] Exact tier/plan and region for each Azure resource. (hot-temp-alert verified: Consumption Logic App, Korea Central.)
- [ ] Confirm both tags on every project resource: `course=cloud-final`, `scenario=S02`.
- [ ] Record at least three genuine problems, their exact fixes and proof. Do not invent fixes.
- [ ] Add the actual Logic App workflow export and demo-video link.
- [ ] Verify no credentials in current files or Git history; a default-branch code search alone is not a complete history audit.

## Google Classroom hand-in

- [ ] Open the correct Google Classroom course and assignment.
- [ ] Attach the GitHub repository URL as a link.
- [ ] Attach the required evidence screenshots (or a ZIP of the `docs/evidence/` folder, if the assignment accepts ZIP files).
- [ ] Add the demo video link (unlisted YouTube or Google Drive) and confirm its sharing permission lets the instructor view it.
- [ ] Attach any additional report/export files requested in the Classroom assignment.
- [ ] Reopen the submitted assignment and verify every attachment/link is visible.

## Final hand-in

- [ ] Open the repository URL in a private browser window.
- [ ] Open the demo-video URL in a private browser window.
- [ ] Submit the repository URL and required artifacts through Google Classroom.
- [ ] Keep the Azure resources running until the defense has been graded.
