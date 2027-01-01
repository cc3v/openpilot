#!/usr/bin/env bash
# SRNav C3 bridge autostart (repo-contained; restored by installing this branch)
if [ -f /data/openpilot/srnav_bridge/srnav_startup.sh ]; then
  /bin/sh /data/openpilot/srnav_bridge/srnav_startup.sh
fi


exec ./launch_chffrplus.sh
