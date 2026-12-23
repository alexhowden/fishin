#!/bin/sh
cd "$(dirname "$0")" || exit 1
savedir=/mnt/SDCARD/Saves/Fishin
mkdir -p "$savedir"
./fishin > "$savedir/fishin.log" 2>&1
