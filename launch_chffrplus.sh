#!/usr/bin/env bash

DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" >/dev/null && pwd )"

source "$DIR/launch_env.sh"

function agnos_init {
  # TODO: move this to agnos
  sudo rm -f /data/etc/NetworkManager/system-connections/*.nmmeta
  rm -f /data/scons_cache/config.lock

  # set success flag for current boot slot
  sudo abctl --set_success

  # Check if AGNOS update is required
  if [ "$(< /VERSION)" != "$AGNOS_VERSION" ]; then
    if printf '%s\n' $AGNOS_ACCEPTED_VERSIONS | grep -qxF "$(< /VERSION)"; then
      # The running OS is one this branch accepts. Leave it alone: forcing the
      # updater here either reboots straight back into the same mismatch or
      # retries forever, and the device never gets past the comma logo.
      echo "AGNOS $(< /VERSION) is accepted; keeping it and starting openpilot."
    else
      AGNOS_PY="$DIR/openpilot/common/hardware/comma/agnos.py"
      MANIFEST="$DIR/openpilot/system/hardware/comma/agnos.json"
      if "$AGNOS_PY" --verify "$MANIFEST"; then
        sudo reboot
      fi
      while true; do
        "$DIR/openpilot/common/hardware/comma/updater" "$AGNOS_PY" "$MANIFEST"
      done
    fi
  fi
}

function staged_os_is_compatible {
  local staged="$1" staged_version current
  staged_version="$(sed -n 's/^[[:space:]]*export AGNOS_VERSION="\([^"]*\)".*/\1/p' "$staged/launch_env.sh" 2>/dev/null | head -1)"
  [ -n "$staged_version" ] || return 0
  # A staged tree that knows about accepted AGNOS versions can start on the
  # running OS, so it is safe to install.
  if grep -q "AGNOS_ACCEPTED_VERSIONS" "$staged/launch_env.sh" 2>/dev/null; then
    return 0
  fi
  current="$(< /VERSION)"
  [ "$staged_version" = "$current" ]
}

function launch {
  # Remove orphaned git lock if it exists on boot
  [ -f "$DIR/.git/index.lock" ] && rm -f "$DIR/.git/index.lock"

  # Check to see if there's a valid overlay-based update available. Conditions
  # are as follows:
  #
  # 1. The DIR init file has to exist, with a newer modtime than anything in
  #    the DIR Git repo. This checks for local development work or the user
  #    switching branches/forks, which should not be overwritten.
  # 2. The FINALIZED consistent file has to exist, indicating there's an update
  #    that completed successfully and synced to disk.

  # A staged overlay carries its own launch_env.sh. If that file predates the
  # accepted-AGNOS list, installing the overlay would bring back the updater
  # loop that keeps the device on the comma logo, so refuse it unless the OS
  # it expects is the one already running.
  if [ -f "${DIR}/.overlay_init" ] && [ -d "${DIR}/.git" ]; then
    find "${DIR}/.git" -newer "${DIR}/.overlay_init" | grep -q '.' 2> /dev/null
    if [ $? -eq 0 ]; then
      echo "${DIR} has been modified, skipping overlay update installation"
    else
      if [ -f "${STAGING_ROOT}/finalized/.overlay_consistent" ]; then
        if ! staged_os_is_compatible "${STAGING_ROOT}/finalized"; then
          echo "Staged update expects a different or unverified AGNOS version; skipping installation."
        elif [ ! -d /data/safe_staging/old_openpilot ]; then
          echo "Valid overlay update found, installing"
          LAUNCHER_LOCATION="${BASH_SOURCE[0]}"

          mv "$DIR" /data/safe_staging/old_openpilot
          mv "${STAGING_ROOT}/finalized" "$DIR"
          cd "$DIR"
          # releases before the openpilot/ move can't swap AGNOS on newer AGNOS, use ours
          [ ! -L system/hardware/tici/agnos.json ] && /data/safe_staging/old_openpilot/openpilot/common/hardware/comma/agnos.py --verify system/hardware/tici/agnos.json && sudo reboot

          echo "Restarting launch script ${LAUNCHER_LOCATION}"
          unset AGNOS_VERSION AGNOS_ACCEPTED_VERSIONS AGNOS_UPDATE_POLICY
          exec "${LAUNCHER_LOCATION}"
        else
          echo "openpilot backup found, not updating"
          # TODO: restore backup? This means the updater didn't start after swapping
        fi
      fi
    fi
  elif [ -f "${DIR}/.overlay_init" ]; then
    # No .git means this tree was installed by hand (a branch archive or an
    # extracted copy) rather than fetched by the updater. There is no git
    # history to compare the staged overlay against, and swapping the tree
    # would silently undo that install, so keep what is installed.
    echo "${DIR} has no git checkout; keeping the installed tree and skipping overlay update installation"
  fi

  # handle pythonpath
  ln -sfn "$(pwd)" /data/pythonpath
  export PYTHONPATH="$PWD"

  # submodule package symlinks for PYTHONPATH imports on device.
  # on PC these come from editable installs via pyproject.toml / uv.
  ln -sfn msgq_repo/msgq msgq
  ln -sfn opendbc_repo/opendbc opendbc
  ln -sfn rednose_repo/rednose rednose
  ln -sfn teleoprtc_repo/teleoprtc teleoprtc
  ln -sfn tinygrad_repo/tinygrad tinygrad

  # hardware specific init
  if [ -f /AGNOS ]; then
    agnos_init
  fi

  # write tmux scrollback to a file
  tmux capture-pane -pq -S-1000 > /tmp/launch_log

  # start manager
  cd openpilot/system/manager
  if [ ! -f "$DIR/prebuilt" ]; then
    ./build.py
  fi
  ./manager.py

  # if broken, keep on screen error
  while true; do sleep 1; done
}

launch
