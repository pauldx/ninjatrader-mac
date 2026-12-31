#!/bin/bash
# Closes NinjaTrader the normal way and starts it again. Never forces it: if it asks something, the user answers.
. "$(dirname "${BASH_SOURCE[0]}")/env.sh"
running() { pgrep -f "$WINEPREFIX/drive_c/Program Files/NinjaTrader 8/bin/NinjaTrader.exe" > /dev/null; }
if running; then
  "$ROOT/scripts/move-together.sh" --close
  for ((i = 0; i < ${WAIT:-45}; i++)); do running || break; sleep 1; done
  if running; then echo "NinjaTrader is still open. Answer its question, then run this again."; exit 1; fi
  sleep 3   # let the helper end too
fi
open "$ROOT/dist/NinJaTrader_UnCorked_MacOS.app"
for ((i = 0; i < 20; i++)); do running && { echo "NinjaTrader started"; exit 0; }; sleep 1; done
echo "NinjaTrader did not start, see logs/run.log"; exit 1
