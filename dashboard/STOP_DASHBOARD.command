#!/bin/bash
set -u
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
SERVER_SCRIPT="$SCRIPT_DIR/serve_dashboard.py"
PIDFILE="$SCRIPT_DIR/.sensecloud_server.pid"

if [ -s "$PIDFILE" ]; then
  PID="$(cat "$PIDFILE" 2>/dev/null || true)"
  CMD=""
  if [ -n "$PID" ]; then CMD="$(ps -p "$PID" -o command= 2>/dev/null || true)"; fi
  case "$CMD" in
    *"$SERVER_SCRIPT"*)
      kill "$PID" 2>/dev/null || true
      echo "SENSECLOUD dashboard server stopped."
      ;;
    *)
      echo "No active SENSECLOUD server for this package was found."
      ;;
  esac
  rm -f "$PIDFILE"
else
  echo "No active SENSECLOUD server for this package was found."
fi
read -r -p "Press Enter to close this window..." _ || true
