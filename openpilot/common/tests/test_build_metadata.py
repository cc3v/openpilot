"""Starting on a tree that was installed by hand.

openpilot reads its build metadata while the manager starts up: the version
from version.h, the release notes from RELEASES.md and the git coordinates
from the checkout. A tree installed by hand (a branch archive or an
extracted copy) has neither build.json nor a git checkout, and the metadata
lookup used to raise. The manager imports it before it starts any process,
so the device stayed on the comma logo.

The version and the release notes are in the tree, so the device can start
on it; only the git coordinates stay unknown.

These checks run the lookup in a child process, because it is the manager
that has to survive it.
"""
import ast
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[3]
VERSION_PY = ROOT / "openpilot" / "common" / "version.py"

# The lookup is pulled out of the module instead of imported, because the
# module pulls in the whole cloudlog stack.
LOAD_METADATA = """
import ast, json, os, pathlib, sys, tempfile
from dataclasses import dataclass

source = open(sys.argv[1], encoding='utf-8').read()
tree = ast.parse(source)
wanted = {'get_version', 'get_release_notes', 'get_build_metadata',
          'build_metadata_from_dict', 'OpenpilotMetadata', 'BuildMetadata'}
body = [node for node in tree.body if getattr(node, 'name', None) in wanted]
namespace = {
    'os': os, 'json': json, 'pathlib': pathlib, 'dataclass': dataclass,
    'cloudlog': type('C', (), {'exception': staticmethod(lambda *a: None),
                               'warning': staticmethod(lambda *a: None)})(),
    'BASEDIR': sys.argv[2], 'BUILD_METADATA_FILENAME': 'build.json',
}
exec(compile(ast.Module(body=body, type_ignores=[]), '<version>', 'exec'), namespace)

root = sys.argv[3]
try:
    metadata = namespace['get_build_metadata'](root)
except Exception as error:
    print(json.dumps({'error': type(error).__name__ + ': ' + str(error)}))
else:
    print(json.dumps({'channel': metadata.channel,
                      'version': metadata.openpilot.version,
                      'commit': metadata.openpilot.git_commit,
                      'origin': metadata.openpilot.git_origin}))
"""


class BuildMetadataTest(unittest.TestCase):

  def _lookup(self, root):
    result = subprocess.run([sys.executable, "-c", LOAD_METADATA,
                             str(VERSION_PY), str(ROOT), str(root)],
                            check=False, capture_output=True, text=True)
    self.assertEqual(result.returncode, 0, result.stderr[-2000:])
    return json.loads(result.stdout.strip().splitlines()[-1])

  def _tree_without_git(self, directory):
    """A tree that has the sources but no git checkout."""
    (directory / "openpilot").symlink_to(ROOT / "openpilot")
    # The release notes live in RELEASES.md on StarPilot and in CHANGELOG.md
    # on sunnypilot; whichever this tree has is what the lookup reads.
    for name in ("RELEASES.md", "CHANGELOG.md"):
      source = ROOT / name
      if source.exists():
        (directory / name).symlink_to(source)
    return directory

  def test_tree_without_git_still_provides_metadata(self):
    """A hand-installed tree must not stop the manager from starting."""
    with tempfile.TemporaryDirectory() as name:
      root = self._tree_without_git(Path(name))
      metadata = self._lookup(root)
    self.assertNotIn("error", metadata, metadata.get("error"))
    self.assertTrue(metadata["version"], "the version is in the tree and must be found")
    self.assertEqual(metadata["channel"], "unknown")
    self.assertEqual(metadata["commit"], "unknown")

  def test_build_json_is_preferred(self):
    """A build.json still wins over the fallback."""
    with tempfile.TemporaryDirectory() as name:
      root = self._tree_without_git(Path(name))
      (root / "build.json").write_text(json.dumps({
        "channel": "testing",
        "openpilot": {"version": "1.2.3", "git_commit": "abc123"},
      }))
      metadata = self._lookup(root)
    self.assertNotIn("error", metadata, metadata.get("error"))
    self.assertEqual(metadata["channel"], "testing")
    self.assertEqual(metadata["version"], "1.2.3")
    self.assertEqual(metadata["commit"], "abc123")

  def test_the_metadata_lookup_does_not_raise_for_a_missing_tree(self):
    """A tree that is not there at all still raises, that is a real error."""
    with tempfile.TemporaryDirectory() as name:
      metadata = self._lookup(Path(name))
    self.assertIn("error", metadata)


if __name__ == "__main__":
  unittest.main()
