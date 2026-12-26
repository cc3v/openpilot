"""Boot-path checks for the AGNOS and overlay handling in launch_chffrplus.sh.

The device stays on the comma logo when the boot script cannot start
openpilot: an AGNOS version mismatch sends the boot into the updater loop,
and a staged overlay that does not fit the running OS replaces the installed
tree. Both are decided in shell, so these checks drive the real functions
against disposable files instead of mocking them away.
"""
import os
from pathlib import Path
import re
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[4]


def shell_function(path, name):
  """Return one shell function from a launcher script as standalone source."""
  source = path.read_text()
  match = re.search(r'function ' + re.escape(name) + r'(?:\(\))? \{', source)
  assert match is not None, f"{name} is not defined in {path}"
  start = match.start()
  return source[start:source.index('\n}\n', start) + 3]


class AgnosBootTest(unittest.TestCase):
  """agnos_init must not trap the device in the AGNOS updater loop."""

  def _run_agnos_init(self, device_version, accepted_versions, timeout=5):
    """Run agnos_init against a fake device and report what it did."""
    with tempfile.TemporaryDirectory() as directory:
      root = Path(directory)
      version_file = root / "VERSION"
      version_file.write_text(device_version)
      calls = root / "calls"
      calls.write_text("")

      fake = root / "openpilot" / "common" / "hardware" / "comma"
      fake.mkdir(parents=True)
      # The verifier succeeds only when the manifest matches, which is the
      # case that leads to a reboot.
      (fake / "agnos.py").write_text('#!/bin/sh\nprintf "verify\\n" >> "$CALL_LOG"\nexit 0\n')
      (fake / "updater").write_text('#!/bin/sh\nprintf "updater\\n" >> "$CALL_LOG"\nexit 0\n')
      for name in ("agnos.py", "updater"):
        (fake / name).chmod(0o700)

      launcher = (ROOT / "launch_chffrplus.sh").read_text().replace("/VERSION", str(version_file))
      body = shell_function(ROOT / "launch_chffrplus.sh", "agnos_init")
      body = body.replace("/VERSION", str(version_file))
      script = body + r'''
sudo() { printf "sudo\0" >> "$CALL_LOG"; printf '%s\0' "$@" >> "$CALL_LOG"; return 0; }
agnos_init
'''

      environment = dict(
        os.environ,
        DIR=str(root),
        CALL_LOG=str(calls),
        AGNOS_VERSION="20.8-sunnypilot.1",
        AGNOS_ACCEPTED_VERSIONS=accepted_versions,
      )
      try:
        result = subprocess.run(["bash", "-c", script], env=environment,
                                check=False, timeout=timeout)
        timed_out = False
      except subprocess.TimeoutExpired:
        timed_out = True
        result = None

      log = calls.read_text()
      return timed_out, result, log

  def test_accepted_os_does_not_enter_the_updater_loop(self):
    """The OS already on the device is accepted, so the boot continues."""
    timed_out, result, log = self._run_agnos_init("20.8.3", "20.8-sunnypilot.1 20.8.3")
    self.assertFalse(timed_out, "agnos_init did not return: it is stuck in the updater loop")
    self.assertNotIn("updater", log, "the AGNOS updater ran for an accepted OS")

  def test_unknown_os_still_goes_through_the_updater(self):
    """An OS we know nothing about keeps the original update behaviour."""
    timed_out, _result, log = self._run_agnos_init("19.0.0", "20.8-sunnypilot.1", timeout=3)
    self.assertIn("verify", log, "the AGNOS update path was not entered")
    self.assertTrue(timed_out or "updater" in log,
                    "the AGNOS updater did not run for an unknown OS")

  def test_matching_os_skips_the_updater(self):
    """The version this branch was built against needs no update."""
    timed_out, _result, log = self._run_agnos_init("20.8-sunnypilot.1", "20.8-sunnypilot.1")
    self.assertFalse(timed_out)
    self.assertNotIn("updater", log)


class StagedOverlayTest(unittest.TestCase):
  """A staged overlay must not be swapped in when it cannot run here."""

  def _compatible(self, staged_version, has_accept_list, device_version):
    with tempfile.TemporaryDirectory() as directory:
      root = Path(directory)
      version_file = root / "VERSION"
      version_file.write_text(device_version)
      staged = root / "finalized"
      staged.mkdir()
      env = staged / "launch_env.sh"
      body = f'export AGNOS_VERSION="{staged_version}"\n'
      if has_accept_list:
        body += 'export AGNOS_ACCEPTED_VERSIONS="$AGNOS_VERSION"\n'
      env.write_text(body)

      function = shell_function(ROOT / "launch_chffrplus.sh", "staged_os_is_compatible")
      script = function.replace("/VERSION", str(version_file))
      script += '\nstaged_os_is_compatible "$STAGED"\n'
      result = subprocess.run(["bash", "-c", script], env=dict(os.environ, STAGED=str(staged)),
                              check=False)
      return result.returncode

  def test_modern_overlay_is_accepted(self):
    """An overlay that knows about accepted OS versions can start anywhere."""
    self.assertEqual(self._compatible("20.8-sunnypilot.1", True, "20.8.3"), 0)

  def test_legacy_overlay_with_other_os_is_refused(self):
    """A legacy overlay expects a different OS, so it must not be installed."""
    self.assertNotEqual(self._compatible("20.8-sunnypilot.1", False, "20.8.3"), 0)

  def test_legacy_overlay_with_matching_os_is_accepted(self):
    """A legacy overlay is fine when it expects the running OS."""
    self.assertEqual(self._compatible("20.8.3", False, "20.8.3"), 0)


class LauncherSourceTest(unittest.TestCase):
  """The launcher itself must keep the guards the tests above rely on."""

  def setUp(self):
    self.source = (ROOT / "launch_chffrplus.sh").read_text()
    self.env = (ROOT / "launch_env.sh").read_text()

  def test_accepted_versions_are_exported(self):
    self.assertIn("AGNOS_ACCEPTED_VERSIONS", self.env)

  def test_installed_os_is_added_to_the_accepted_versions(self):
    self.assertRegex(self.env, r'AGNOS_ACCEPTED_VERSIONS="\$AGNOS_VERSION \$\(</VERSION\)"')

  def test_overlay_swap_requires_a_git_checkout(self):
    """A hand-installed tree has no .git and must not be swapped out."""
    self.assertIn('[ -f "${DIR}/.overlay_init" ] && [ -d "${DIR}/.git" ]', self.source)

  def test_staged_overlay_is_checked_before_the_swap(self):
    self.assertIn("staged_os_is_compatible", self.source)


if __name__ == "__main__":
  unittest.main()
