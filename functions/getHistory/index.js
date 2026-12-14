module.exports = async function (context, req) {
  const fromSeconds = Number(req.params && req.params.from);
  const toSeconds = Number(req.params && req.params.to);

  if (!Number.isSafeInteger(fromSeconds) || !Number.isSafeInteger(toSeconds) ||
      fromSeconds <= 0 || toSeconds <= 0 || fromSeconds >= toSeconds) {
    context.res = {
      status: 400,
      headers: { "Content-Type": "application/json" },
      body: { error: "Use /api/getHistory/{fromUnixSeconds}/{toUnixSeconds} with from earlier than to." }
    };
    return;
  }

  // Cosmos DB performs the date-range filtering in SQL using the route values.
  const readings = Array.isArray(context.bindings.readings)
    ? context.bindings.readings
    : [];

  context.log(
    `C3 getHistory: Cosmos DB returned ${readings.length} S02 reading(s) for the requested range.`
  );

  context.res = {
    status: 200,
    headers: { "Content-Type": "application/json" },
    body: {
      count: readings.length,
      from: new Date(fromSeconds * 1000).toISOString(),
      to: new Date(toSeconds * 1000).toISOString(),
      readings
    }
  };
};
