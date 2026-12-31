# Sourced by the other scripts and by the launcher. Everything is relative to this folder.
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd -P)"
export WINEPREFIX="${WINEPREFIX:-$ROOT/prefix-net48}"
export WINEDEBUG="${WINEDEBUG:--all}"
# macOS removes DYLD_* whenever a system program starts another one, so set it right before starting Wine.
export DYLD_FALLBACK_LIBRARY_PATH="$ROOT/wine/lib/external:/usr/local/lib:/usr/lib"
# A changed wine.inf makes Wine update the Windows folder at its next start. With .NET loaded that stops at a rundll32
# error, so call this before starting Wine: it does the update without .NET. Skipped while this folder is in use.
update_prefix() {
  local stamp p
  stamp="$(cat "$WINEPREFIX/.update-timestamp" 2>/dev/null)" || return 0    # not set up yet
  [ "$stamp" != disable ] && [ "$stamp" != "$(stat -f %m "$ROOT/wine/share/wine/wine.inf")" ] || return 0
  for p in $(pgrep -x wineserver); do
    ps eww -o command= -p "$p" | grep -qE "WINEPREFIX=$WINEPREFIX( |\$)" && return 0
  done
  mkdir -p "$ROOT/logs"
  WINEDLLOVERRIDES="mscoree,mshtml=" "$ROOT/wine/bin/wine" wineboot -u > "$ROOT/logs/wineboot-update.log" 2>&1 || return 1
  "$ROOT/wine/bin/wineserver" -w
}
