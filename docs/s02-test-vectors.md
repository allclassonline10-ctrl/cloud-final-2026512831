# S02 Scenario Logic and Test Vectors

## Absolute humidity

`absHumidity` is measured in g/m³ and rounded to two decimal places.

```
absHumidity =
(6.112 × exp((17.67 × T) / (T + 243.5)) × RH × 2.1674)
 / (273.15 + T)
```

T = temperature in °C; RH = relative humidity in percent.

## Status bands

- Below 12: `TOO DRY`
- 12 to below 18: `GOOD`
- 18 or higher: `SATURATED`

## Professor-provided test vectors

| Temperature | Relative humidity | Expected absolute humidity | Expected status |
|---:|---:|---:|---|
| 18°C | 90% | 13.82 g/m³ | GOOD |
| 15°C | 60% | 7.69 g/m³ | TOO DRY |

## Independent formula check

The formula above was independently recalculated for both professor-provided vectors:

| Input | Recalculated value | Band check |
|---|---:|---|
| 18°C, 90% RH | 13.82 g/m³ | 12 ≤ 13.82 < 18 → GOOD |
| 15°C, 60% RH | 7.69 g/m³ | 7.69 < 12 → TOO DRY |

**Important:** This is a calculation check against the scenario formula, not proof that the deployed Azure Function was executed with these inputs. Before submission, run both vectors through the deployed processing path and capture genuine Cosmos DB documents showing the result.

## Deployment verification record

- [ ] Run 18°C / 90% through the deployed pipeline and capture the Cosmos DB document.
- [ ] Run 15°C / 60% through the deployed pipeline and capture the Cosmos DB document.
- [ ] Confirm the dashboard shows the matching status colour for each vector.
- [ ] Retain screenshots in `docs/evidence/`.
