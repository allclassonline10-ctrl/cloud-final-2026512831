#!/bin/bash
# SENSECLOUD launcher: always uses the Azure CORS-approved origin.
set -u
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
SERVER_SCRIPT="$SCRIPT_DIR/serve_dashboard.py"
PIDFILE="$SCRIPT_DIR/.sensecloud_server.pid"
LOGFILE="$SCRIPT_DIR/.sensecloud_server.log"
PORT=8000
URL="http://localhost:8000/"

pause_exit() {
  echo ""
  read -r -p "Press Enter to close this window..." _ || true
  exit "${1:-0}"
}

if ! command -v python3 >/dev/null 2>&1; then
  echo "ERROR: Python 3 is required."
  pause_exit 1
fi
if [ ! -f "$SCRIPT_DIR/index.html" ] || [ ! -f "$SCRIPT_DIR/assets/oyster-mushroom-bg.jpg" ] || [ ! -f "$SERVER_SCRIPT" ]; then
  echo "ERROR: Package files are incomplete. Extract the entire ZIP folder first."
  pause_exit 1
fi

if [ -s "$PIDFILE" ]; then
  OLD_PID="$(cat "$PIDFILE" 2>/dev/null || true)"
  OLD_CMD=""
  if [ -n "$OLD_PID" ]; then OLD_CMD="$(ps -p "$OLD_PID" -o command= 2>/dev/null || true)"; fi
  case "$OLD_CMD" in
    *"$SERVER_SCRIPT"*)
      if curl --silent --fail --max-time 2 "$URL" >/dev/null 2>&1; then
        echo "SENSECLOUD is already running at the required URL: $URL"
        open "$URL"
        pause_exit 0
      fi
      kill "$OLD_PID" 2>/dev/null || true
      sleep 0.3
      ;;
  esac
  rm -f "$PIDFILE"
fi

if lsof -nP -iTCP:"$PORT" -sTCP:LISTEN >/dev/null 2>&1; then
  echo "ERROR: Port 8000 is occupied by another application."
  echo "SENSECLOUD must use exactly: $URL"
  echo "Close the other local server using port 8000, then double-click START_DASHBOARD.command again."
  pause_exit 1
fi

nohup python3 "$SERVER_SCRIPT" "$SCRIPT_DIR" "$PIDFILE" >"$LOGFILE" 2>&1 </dev/null &
SERVER_PID=$!

READY=0
for _ in {1..40}; do
  if curl --silent --fail --max-time 2 "$URL" >/dev/null 2>&1; then
    READY=1
    break
  fi
  if ! kill -0 "$SERVER_PID" 2>/dev/null; then break; fi
  sleep 0.25
done

if [ "$READY" -ne 1 ]; then
  echo "ERROR: Dashboard could not start on port 8000."
  echo "Details: $LOGFILE"
  cat "$LOGFILE" 2>/dev/null || true
  pause_exit 1
fi

open "$URL"
echo "SENSECLOUD opened automatically at the fixed URL: $URL"
echo "Do not change the URL and do not use VS Code Live Server."
echo "To stop it, double-click STOP_DASHBOARD.command."
pause_exit 0
