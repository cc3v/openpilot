"""The cereal schema has to compile.

capnp compiles a schema into ordinals, and a group shares the ordinal space
of its parent struct. Two members with the same ordinal are a hard error:
the compiler aborts the process instead of raising, so the failure cannot be
caught and the process that imported the schema dies with it. The manager
imports openpilot.cereal while starting up, so a broken schema leaves the
device on the comma logo with openpilot never coming up.

The schema is compiled in a child process here, because the failure mode is
an abort rather than an exception.
"""
import os
from pathlib import Path
import subprocess
import sys
import unittest

ROOT = Path(__file__).resolve().parents[3]
CEREAL = ROOT / "openpilot" / "cereal"
OPENDBC = ROOT / "opendbc_repo" / "opendbc" / "car"


class SchemaCompilesTest(unittest.TestCase):
  """Every schema in the cereal package has to compile."""

  def _compile(self, schema):
    script = (
      "import capnp, sys\n"
      f"capnp.load({str(schema)!r}, imports=[{str(CEREAL)!r}, {str(OPENDBC)!r}])\n"
    )
    return subprocess.run([sys.executable, "-c", script], check=False,
                          capture_output=True, text=True)

  def test_log_schema_compiles(self):
    result = self._compile(CEREAL / "log.capnp")
    self.assertEqual(result.returncode, 0,
                     f"log.capnp does not compile:\n{result.stderr[-2000:]}")

  def test_custom_schema_compiles(self):
    result = self._compile(CEREAL / "custom.capnp")
    self.assertEqual(result.returncode, 0,
                     f"custom.capnp does not compile:\n{result.stderr[-2000:]}")


if __name__ == "__main__":
  unittest.main()
