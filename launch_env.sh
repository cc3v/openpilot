#!/usr/bin/env bash

export OMP_NUM_THREADS=1
export MKL_NUM_THREADS=1
export NUMEXPR_NUM_THREADS=1
export OPENBLAS_NUM_THREADS=1
export VECLIB_MAXIMUM_THREADS=1

if [ -z "$AGNOS_VERSION" ]; then
  export AGNOS_VERSION="20.8-sunnypilot.1"
fi

# The OS already installed on the device counts as acceptable.
#
# Without this list the boot enters launch_chffrplus.sh's AGNOS updater loop
# whenever /VERSION differs from the version this tree was built against:
# the updater either reboots into the same mismatch again or retries forever.
# The device then never comes past the comma logo. Keeping the running OS
# acceptable lets openpilot start on it instead.
export AGNOS_ACCEPTED_VERSIONS="$AGNOS_VERSION"
if [ -r /VERSION ]; then
  export AGNOS_ACCEPTED_VERSIONS="$AGNOS_VERSION $(</VERSION)"
fi
export AGNOS_UPDATE_POLICY="auto"

export STAGING_ROOT="/data/safe_staging"
