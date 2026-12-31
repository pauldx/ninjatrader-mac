# Sourced by the other scripts and by the launcher. Everything is relative to this folder.
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd -P)"
export WINEPREFIX="${WINEPREFIX:-$ROOT/prefix-net48}"
export WINEDEBUG="${WINEDEBUG:--all}"
# macOS removes DYLD_* whenever a system program starts another one, so set it right before starting Wine.
export DYLD_FALLBACK_LIBRARY_PATH="$ROOT/wine/lib/external:/usr/local/lib:/usr/lib"
