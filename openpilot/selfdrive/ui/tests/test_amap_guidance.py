"""The Amap guidance strip has to use the same raylib binding as the UI.

openpilot renders through raylib_nb everywhere. The guidance strip imported
pyray instead, which is the cffi binding that ships in the same wheel: two
raylib runtimes in one process, so a font or a texture created through one of
them cannot be used by the other. The UI process fails while importing the
strip, and the device stays on the comma logo.

These checks read the module rather than importing it, because importing it
needs a rendered raylib context.
"""
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[4]
MODULE = ROOT / "openpilot" / "selfdrive" / "ui" / "sunnypilot" / "onroad" / "amap_guidance.py"


class AmapGuidanceBindingTest(unittest.TestCase):

  def setUp(self):
    self.source = MODULE.read_text()

  def test_module_exists(self):
    self.assertTrue(MODULE.is_file())

  def test_uses_raylib_nb(self):
    self.assertIn("import raylib_nb as rl", self.source)

  def test_does_not_use_the_cffi_binding(self):
    self.assertNotIn("import pyray", self.source)

  def test_does_not_use_cffi_pointers(self):
    """raylib_nb takes the codepoints as a list, not as a cffi pointer."""
    self.assertNotIn("rl.ffi", self.source)

  def test_font_is_loaded_with_a_codepoint_list(self):
    calls = [line for line in self.source.splitlines() if "rl.load_font_ex(" in line]
    self.assertTrue(calls, "no font is loaded")
    for line in calls:
      self.assertIn("codepoints", line,
                    f"load_font_ex is called without the codepoint list: {line.strip()}")
      self.assertNotIn("cp_ptr", line)


if __name__ == "__main__":
  unittest.main()
