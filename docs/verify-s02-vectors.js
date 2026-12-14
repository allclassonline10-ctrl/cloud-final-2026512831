// Independent local calculation check for the S02 scenario card.
// Run with: node docs/verify-s02-vectors.js
// This does NOT call Azure or prove the deployed Function's behavior.

function absoluteHumidity(temperatureC, relativeHumidityPercent) {
  const raw =
    (6.112 *
      Math.exp((17.67 * temperatureC) / (temperatureC + 243.5)) *
      relativeHumidityPercent *
      2.1674) /
    (273.15 + temperatureC);

  return Number(raw.toFixed(2));
}

const vectors = [
  { temperature: 18, humidity: 90, expected: 13.82, status: "GOOD" },
  { temperature: 15, humidity: 60, expected: 7.69, status: "TOO DRY" },
];

let failed = false;

for (const vector of vectors) {
  const actual = absoluteHumidity(vector.temperature, vector.humidity);
  const status =
    actual < 12 ? "TOO DRY" :
    actual < 18 ? "GOOD" :
    "SATURATED";

  const passed = actual === vector.expected && status === vector.status;
  console.log(
    `${passed ? "PASS" : "FAIL"} | ${vector.temperature}°C, ${vector.humidity}% RH | ${actual} g/m³ | ${status}`
  );

  if (!passed) failed = true;
}

if (failed) process.exitCode = 1;
