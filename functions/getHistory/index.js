module.exports = async function (context, req) {
  const fromSeconds = Number(req.params && req.params.from);
  const toSeconds = Number(req.params && req.params.to);
  if (!Number.isSafeInteger(fromSeconds) || !Number.isSafeInteger(toSeconds) ||
      fromSeconds <= 0 || toSeconds <= 0 || fromSeconds >= toSeconds) {
    context.res = {
      status: 400, headers: { "Content-Type": "application/json" },
      body: { error: "Use /api/getHistory/{fromUnixSeconds}/{toUnixSeconds} with from earlier than to." }
    };
    return;
  }
  const fromMs = fromSeconds * 1000;
  const toMs = toSeconds * 1000;
  const source = Array.isArray(context.bindings.readings) ? context.bindings.readings : [];
  const readings = source.filter(item => {
    const timestamp = Date.parse(item.receivedAt);
    return Number.isFinite(timestamp) && timestamp >= fromMs && timestamp <= toMs;
  }).sort((a, b) => Date.parse(a.receivedAt) - Date.parse(b.receivedAt));
  context.log(`C3 getHistory: scanned ${source.length}; returning ${readings.length} S02 reading(s).`);
  context.res = {
    status: 200, headers: { "Content-Type": "application/json" },
    body: { count: readings.length, from: new Date(fromMs).toISOString(), to: new Date(toMs).toISOString(), readings }
  };
};