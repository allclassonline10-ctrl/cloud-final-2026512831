module.exports = async function (context, documents) {
  const docs = Array.isArray(documents) ? documents : [documents];
  context.bindings.signalRMessages = docs.map(doc => ({
    target: "newReading",
    arguments: [{
      id: doc.id, deviceId: doc.deviceId, scenario: doc.scenario,
      temperature: doc.temperature, humidity: doc.humidity,
      absHumidity: doc.absHumidity, status: doc.status,
      humidityAlert: doc.humidityAlert, highTemp: doc.highTemp,
      msgCount: doc.msgCount, deviceTimestamp: doc.deviceTimestamp,
      receivedAt: doc.receivedAt
    }]
  }));
  context.log(`Broadcast ${docs.length} reading(s) from shared Cosmos DB.`);
};