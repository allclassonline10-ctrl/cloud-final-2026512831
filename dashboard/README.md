# SENSECLOUD S02 Dashboard

## Main source
- `index.html` — committed dashboard frontend. It calls Azure Functions readings/history APIs and SignalR negotiation, renders current metrics/status/trend, and includes the C3 historical chart.

## Required companion files from the supplied package
The HTML references `./assets/oyster-mushroom-bg.jpg`. The original package also includes:
- `assets/oyster-mushroom-bg.jpg`
- `serve_dashboard.py`
- `START_DASHBOARD.command`
- `STOP_DASHBOARD.command`

These companion binary/script files are not yet present in this GitHub folder. Do not treat the dashboard package as fully portable from GitHub until they are added.

## Run
Keep `index.html`, the complete `assets/` folder, server script and launcher scripts together. On macOS use the supplied launcher and open exactly `http://localhost:8000/`. Do not switch to another port or use VS Code Go Live; the deployed Function App CORS setup was configured for this origin.

## Security
No device primary key, SAS token or connection string belongs in browser-side code.

## Verification
The supplied local browser screenshot showed API connected, SignalR Live, current S02 readings, environment status, trend chart and C3 history chart. This is evidence of the local dashboard session only; it does not independently verify every Azure service.
