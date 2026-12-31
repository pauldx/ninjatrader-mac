#!/bin/bash
# Lines up the open NinjaTrader windows without overlap: Control Center on top, charts and the rest below it.
# "--arrange" makes the helper do this once and end; the one that moves the windows together keeps running.
exec "$(dirname "${BASH_SOURCE[0]}")/move-together.sh" --arrange
