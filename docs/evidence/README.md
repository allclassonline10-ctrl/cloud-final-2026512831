# Required Evidence — Professor's exact 10 items

Save genuine screenshots in this folder. Do not create mockups or label a configuration screenshot as proof of a successful email delivery. Blur every key, connection string and token.

1. **Wokwi serial monitor:** messages being sent by `s02-2026512831`; show the 45-second interval and successful IoT Hub connection.
2. **IoT Hub Overview or Metrics:** messages received by the Hub.
3. **Blob Storage:** container with archived raw telemetry files.
4. **Cosmos DB Data Explorer:** one S02 document showing `absHumidity` and `status`.
5. **Function log stream:** `processTelemetry` running successfully.
6. **Dashboard:** live data, the status colour, and the S02 absolute-humidity trend-arrow widget.
7. **Logic App alert email:** received email with subject format `[S02] Mushroom ALERT: <temperature> C, <humidity> %`.
8. **Azure Monitor silent-device email:** received notification for the 15-minute silent-device condition.
9. **C3 extension working:** historical date-range API/chart showing absolute-humidity readings.
10. **Cost Management:** remaining Azure for Students credit.

## Current material shown in chat

Azure Portal screenshots currently available in the conversation show Blob Storage containers/raw telemetry, Cosmos DB S02 records, successful Logic App run history and Outlook action output (HTTP 200), Event Grid humidity filter, and the updated Azure Monitor silent-device rule/action group.

These screenshots still need to be uploaded as image files into this folder. They do not replace missing evidence items above. In particular, an Outlook connector HTTP 200 result is not the same as a screenshot of the received email, and an alert-rule configuration is not proof that the silent-device email was received.

## Additional Azure Portal screenshot received — 14 December 2026

The user supplied a genuine Azure Portal overview/run-history screenshot for Logic App `hot-temp-alert`. Visible facts:

- Resource group: `nazmul-iot`
- Region: `Korea Central`
- Subscription: `Azure for Students`
- Status: `Enabled`
- Workflow type: `Stateful`
- Definition summary: `1 trigger, 1 action`
- Runs in the last 24 hours: `49 successful, 1 failed`
- Tags visible: `course=cloud-final`, `scenario=S02`
- Run history list displays multiple `Succeeded` entries.

This supports the Logic App resource overview, tags, and existence of successful recent runs. It does **not** show the details of a specific run, prove the failed run's cause, or prove receipt of an email. Keep the original screenshot as supplementary evidence; the image itself has not been committed to this repository by this documentation update.

## Additional Logic App run-details screenshot received — 14 December 2026

A genuine Azure Logic App run-history designer screenshot was supplied for `hot-temp-alert`.

Visible evidence:
- Selected run: Dec 14, 2026, 11:02:26 PM (portal local display time).
- Overall run status: **Succeeded**.
- Duration: **2.21 seconds**.
- Trigger `When an HTTP request is received`: green check (succeeded).
- Action `Send an email (V2)`: green check (succeeded).
- The run-history list also shows multiple other green successful entries.

This is direct evidence that the selected Logic App execution completed both the HTTP request trigger and Outlook email action successfully. The screenshot does not expose the email body/recipient or the recipient's inbox, so retain a separate received-email screenshot as item 07. The screenshot itself has not been uploaded into this repository by this documentation update.

## Actual Logic App alert email received — 14 December 2026

A genuine Gmail inbox screenshot was supplied showing the received S02 alert email.

Visible details:
- Subject: `[S02] Mushroom ALERT: 48.7 C, 51 %`
- Sender display: `Md Nazmul Hoque via outlook.com`
- Device: `s02-2026512831`
- Scenario/body heading: `S02 Mushroom Farm Alert`
- Temperature: `48.7 C`
- Humidity: `51 %`
- Time (KST) in message: `2026-12-14 23:02:25`
- Body says the telemetry matched the configured Event Grid alert filter and directs the reader to the dashboard.

**Important sender-authentication caveat:** Gmail displayed a yellow warning: it could not verify the message and cautioned that it appeared to be sent from the recipient's account. This screenshot proves the alert message arrived in the inbox and its contents match the configured S02 alert, but it does not establish SPF/DKIM/DMARC alignment or rule out sender-authentication problems. Do not click links or treat the warning as harmless without checking the message's “Show original” authentication results and the Outlook connector sender configuration.

The screenshot itself is supporting evidence supplied in the conversation; it has not been uploaded into this repository by this documentation update.

## Follow-up Gmail inbox screenshot — same S02 alert, 14 December 2026

A second screenshot of the same received message was supplied. It again shows:
- Subject: `[S02] Mushroom ALERT: 48.7 C, 51 %`
- Sender display: `Md Nazmul Hoque via outlook.com`
- Device `s02-2026512831`, temperature `48.7 C`, humidity `51 %`, KST `2026-12-14 23:02:25`.
- The yellow sender-warning banner from the earlier screenshot is not visible in this follow-up view.

This is a clearer inbox-content capture, but the absence of the banner in this screenshot does not prove SPF/DKIM/DMARC passed. Sender authentication remains unverified until Gmail “Show original” displays the authentication results. The image itself has not been uploaded to this repository by this documentation update.

## Gmail “Show original” authentication results — 14 December 2026

A genuine Gmail Original message screenshot was supplied for the S02 alert email.

Visible headers/summary:
- From: `Md Nazmul Hoque <mnnazmulhoque818@gmail.com>`
- To: `mnnazmulhoque818@gmail.com`
- Subject: `[S02] Mushroom ALERT: 48.7 C, 51 %`
- Created: 14 December 2026 at 23:02; delivered after 2 seconds.
- SPF: **PASS**, evaluated with IP `2a01:111:f403:d116:0:0:0:2`.
- DKIM: **PASS**, signing domain `outlook.com`.
- DMARC: **FAIL**.

Interpretation: SPF and DKIM authentication individually passed, but DMARC failed. The visible From domain is `gmail.com`, while the DKIM signing domain is `outlook.com`; this suggests a DMARC alignment problem. The screenshot does not show the full raw Authentication-Results/Return-Path headers, so the exact SPF alignment result cannot be independently determined from this summary alone. The email was delivered, but sender-domain authentication/alignment is not fully correct. Do not mark DMARC as passed.

The screenshot itself has not been uploaded to this repository by this documentation update.
