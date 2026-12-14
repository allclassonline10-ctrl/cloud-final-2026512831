# S02 Scenario Logic and Test Vectors

## Absolute humidity
`absHumidity` is measured in g/m³ and rounded to two decimal places.

```
absHumidity =
(6.112 × exp((17.67 × T) / (T + 243.5)) × RH × 2.1674)
 / (273.15 + T)
```

## Status bands
- Below 12: `TOO DRY`
- 12 to below 18: `GOOD`
- 18 or higher: `SATURATED`

## Professor-provided test vectors
| Temperature | Relative humidity | Expected absolute humidity | Expected status |
|---:|---:|---:|---|
| 18°C | 90% | 13.82 g/m³ | GOOD |
| 15°C | 60% | 7.69 g/m³ | TOO DRY |

Run these test vectors against the deployed Function and retain genuine test evidence. Do not claim the vectors passed until execution results have been captured.
