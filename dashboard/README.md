# SENSECLOUD S02 Dashboard

This folder contains the supplied local dashboard package.

## Files
- `index.html`: dashboard UI, Azure Functions API polling, SignalR live updates, duplicate-reading display handling, and C3 history chart.
- `serve_dashboard.py`: local static server bound to port 8000.
- `START_DASHBOARD.command`: macOS launcher.
- `STOP_DASHBOARD.command`: macOS stop script.
- `assets/oyster-mushroom-bg.jpg`: dashboard background image.

## Run on macOS
1. Extract the original dashboard ZIP.
2. Keep all package files and the `assets` folder together.
3. Double-click `START_DASHBOARD.command`.
4. Use exactly `http://localhost:8000/`; the existing Azure Function CORS configuration expects this origin.

## Connected services
The dashboard calls the existing Azure Functions endpoints for readings, history, and SignalR negotiation. It contains no IoT Hub device key. Do not add secrets or connection strings to browser code.

## Verification
Check the API indicator, live SignalR indicator, latest sensor values, and C3 history query in the browser. A local package inspection does not itself prove the deployed Azure endpoints are currently responding.
