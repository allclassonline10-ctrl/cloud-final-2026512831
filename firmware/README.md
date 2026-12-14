# Firmware notes — S02

- Wokwi project: https://wokwi.com/projects/475846696906627073
- Board: ESP32-S3 DevKit
- Sensor: DHT22
- Data pin: GPIO 21
- Device ID: `s02-2026512831`
- Scenario: `S02`
- Telemetry interval: 45 seconds
- Azure IoT Hub host: `nazmul-iot87.azure-devices.net`

## Before running

1. Open the Wokwi project and confirm the ESP32-S3 and DHT22 wiring matches `diagram.json`.
2. In your private working copy of `sketch.ino`, replace the `DEVICE_KEY` placeholder with the currently active device primary key from Azure IoT Hub.
3. Do not commit the real key, paste it into README/screenshots, or share it in chat. Keep the repository copy as a placeholder.
4. Start the simulation and check the Serial Monitor for Wi-Fi, time synchronization, TLS and IoT Hub connection messages, followed by a `[SENT]` JSON telemetry line.
5. Check that the payload includes `deviceId`, `scenario`, `temperature`, `humidity`, `msgCount` and `timestamp`.

## MQTT note

The supplied serial logs showed that the device could connect and send telemetry, but also showed intermittent MQTT disconnect/reconnect messages (including TLS diagnostic output). This remains a known limitation, not a confirmed fix. Do not describe the connection as continuously stable in the demo unless a fresh run demonstrates that.

## Secret handling

The checked-in source intentionally contains the placeholder `PASTE_ACTIVE_IOT_HUB_DEVICE_PRIMARY_KEY_HERE`. The real device key must remain local and must never be committed to GitHub.
