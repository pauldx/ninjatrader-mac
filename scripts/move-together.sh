#!/bin/bash
# Starts the helper that moves all NinjaTrader windows together (move-together.cs). It is compiled on first use
# with the C# compiler of .NET 4.8. The launcher runs this in the background; NinjaTrader works without it.
. "$(dirname "${BASH_SOURCE[0]}")/env.sh"
update_prefix || { echo "Updating the Windows folder failed, see logs/wineboot-update.log" >&2; exit 1; }
SRC="$ROOT/scripts/move-together.cs"
DIR="$WINEPREFIX/drive_c/ninjatrader-mac"
EXE="$DIR/move-together.exe"
if [ ! -f "$EXE" ] || [ "$SRC" -nt "$EXE" ]; then
  mkdir -p "$DIR" && cp "$SRC" "$DIR/" && cd "$DIR" || exit 1
  "$ROOT/wine/bin/wine" 'C:\windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe' /nologo /platform:x64 /target:winexe \
    /out:new.exe move-together.cs && mv -f new.exe "$EXE" || exit 1
fi
exec "$ROOT/wine/bin/wine" "$EXE" "$@"
