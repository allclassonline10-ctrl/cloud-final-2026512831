# SENSECLOUD S02 Dashboard

## Files
- `index.html` — dashboard UI, Azure API polling, SignalR updates, duplicate-reading handling, and the C3 history chart.
- `serve_dashboard.py` — local HTTP server fixed to port 8000 with no-cache headers.
- `START_DASHBOARD.command` — macOS launcher; starts the server and opens `http://localhost:8000/`.
- `STOP_DASHBOARD.command` — stops this package's local server.
- `assets/oyster-mushroom-bg.jpg` — required background image referenced by the dashboard.

## Run on macOS
1. Download or clone the complete repository.
2. Ensure `assets/oyster-mushroom-bg.jpg` is present beside the dashboard files.
3. Double-click `START_DASHBOARD.command`.
4. The launcher opens exactly `http://localhost:8000/`.
5. Do not use another port, `127.0.0.1`, or VS Code Live Server; the Azure Function App CORS configuration expects this origin.
6. If macOS blocks the command, right-click it, choose Open, and confirm.

If port 8000 is occupied, close the other local server and run the launcher again. It deliberately does not choose another port.

To stop the server, double-click `STOP_DASHBOARD.command`.

## API
The existing Azure Functions API base URL is preserved:
`https://dht22func1-hcb0hrc9e8fch8cf.koreacentral-01.azurewebsites.net`

## Security
Do not commit device keys, SAS tokens, connection strings, Function keys, or other credentials. Runtime log and PID files are generated locally and must not be committed.

## Verification
The supplied local browser screenshot showed API connected, SignalR Live, current S02 readings, environment status, trend chart and C3 history chart. This verifies the shown local dashboard session only; it does not independently verify every Azure service.
