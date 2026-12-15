module.exports = async function (context, eventHubMessages) {
  const docs = [];
  const seenReadings = new Set();
  const messages = Array.isArray(eventHubMessages) ? eventHubMessages : [eventHubMessages];
  const systemProperties = (context.bindingData && context.bindingData.systemPropertiesArray) || [];

  messages.forEach((message, i) => {
    let data = message;
    if (Buffer.isBuffer(data)) data = data.toString("utf8");
    if (data && typeof data === "object") {
      if (data.Body !== undefined) data = data.Body;
      else if (data.body !== undefined) data = data.body;
    }
    if (Buffer.isBuffer(data)) data = data.toString("utf8");
    if (typeof data === "string") {
      try { data = JSON.parse(data); }
      catch (err) { context.log.error("Invalid JSON, message skipped:", err.message); return; }
    }
    if (!data || typeof data !== "object") { context.log.warn("Invalid telemetry object, skipped."); return; }

    const props = systemProperties[i] || {};
    const deviceId = props["iothub-connection-device-id"] || props.connectionDeviceId || data.deviceId || "unknown";
    const scenario = data.scenario;
    if (scenario !== "S02") { context.log.warn(`Unexpected scenario: ${scenario}. Message skipped.`); return; }

    if (data.temperature == null || data.humidity == null) { context.log.warn("Missing sensor readings, skipped."); return; }
    const temperature = Number(data.temperature);
    const humidity = Number(data.humidity);
    if (!Number.isFinite(temperature) || !Number.isFinite(humidity) ||
        temperature <= -243.5 || humidity < 0 || humidity > 100) {
      context.log.warn("Invalid sensor values, skipped."); return;
    }

    const rawTimestamp = data.timestamp;
    const deviceTimestamp = rawTimestamp == null ? null : Number(rawTimestamp);
    const validTimestamp = Number.isFinite(deviceTimestamp) ? deviceTimestamp : null;
    const dedupeKey = validTimestamp !== null ? `${deviceId}:${validTimestamp}` : null;
    if (dedupeKey && seenReadings.has(dedupeKey)) { context.log.warn(`Duplicate reading skipped: ${dedupeKey}`); return; }
    if (dedupeKey) seenReadings.add(dedupeKey);

    const absHumidityRaw = (6.112 * Math.exp((17.67 * temperature) / (temperature + 243.5)) * humidity * 2.1674) / (273.15 + temperature);
    const absHumidity = Number(absHumidityRaw.toFixed(2));
    let status;
    if (absHumidity < 12) status = "TOO DRY";
    else if (absHumidity < 18) status = "GOOD";
    else status = "SATURATED";

    const humidityAlert = humidity < 75;
    const highTemp = temperature > 30;
    const receivedAt = new Date().toISOString();
    const readingId = validTimestamp !== null ? `${deviceId}-${validTimestamp}` : `${context.invocationId}-${i}`;

    docs.push({
      id: readingId, deviceId, scenario, temperature, humidity,
      absHumidity, status, humidityAlert, highTemp,
      msgCount: data.msgCount ?? 0,
      deviceTimestamp: validTimestamp, receivedAt
    });
  });

  context.bindings.outputDocuments = docs;
  context.log("S02: Saved " + docs.length + " unique reading(s).");
};
