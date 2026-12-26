#!/usr/bin/env python3
"""Checks that the SRNav bridge matches the StarPilot build it ships with.

The bridge talks to cereal and VisionIPC, so a renamed service or stream turns
into a bridge that starts but never carries a frame. These checks run on a
host, without a device, and pin the names the bridge depends on.
"""
import os
import re
import struct
import subprocess
import sys
import unittest

BRIDGE_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.dirname(BRIDGE_DIR)

sys.path.insert(0, BRIDGE_DIR)

import srnav_c3_bridge as bridge  # noqa: E402


class TopicResolutionTest(unittest.TestCase):
  """A SubMaster cannot subscribe to a topic the build does not publish."""

  def test_unknown_topics_are_dropped(self):
    registry = {"modelV2": 1, "narrowRoadEncodeData": 1}

    class FakeServiceList(dict):
      pass

    saved = sys.modules.get("openpilot.cereal.services")
    module = type(sys)("openpilot.cereal.services")
    module.SERVICE_LIST = registry
    sys.modules["openpilot.cereal.services"] = module
    try:
      topics = bridge._available_topics(
        ("modelV2", "roadEncodeData", "liveCalibration", "narrowRoadEncodeData"))
    finally:
      if saved is None:
        sys.modules.pop("openpilot.cereal.services", None)
      else:
        sys.modules["openpilot.cereal.services"] = saved

    self.assertEqual(topics, ["modelV2", "narrowRoadEncodeData"])

  def test_road_encode_topics_prefer_the_hardware_stream(self):
    self.assertEqual(bridge.ROAD_ENCODE_TOPICS[0], "narrowRoadEncodeData")
    self.assertIn("livestreamNarrowRoadEncodeData", bridge.ROAD_ENCODE_TOPICS)

  def test_base_topics_exist_on_this_build(self):
    """Every always-on topic must be a real service of this checkout."""
    services = os.path.join(REPO_ROOT, "openpilot", "cereal", "services.py")
    with open(services, encoding="utf-8") as f:
      source = f.read()
    declared = set(re.findall(r'^\s*"([A-Za-z0-9_]+)":\s*\(', source, re.M))
    for topic in bridge.BASE_TOPICS:
      self.assertIn(topic, declared, f"{topic} is not a service of this build")

  def test_road_topics_exist_on_this_build(self):
    services = os.path.join(REPO_ROOT, "openpilot", "cereal", "services.py")
    with open(services, encoding="utf-8") as f:
      source = f.read()
    declared = set(re.findall(r'^\s*"([A-Za-z0-9_]+)":\s*\(', source, re.M))
    for topic in bridge.ROAD_ENCODE_TOPICS:
      self.assertIn(topic, declared, f"{topic} is not a service of this build")


class SourceCompatibilityTest(unittest.TestCase):
  """The bridge must not name a service or stream this build lacks."""

  def setUp(self):
    with open(os.path.join(BRIDGE_DIR, "srnav_c3_bridge.py"), encoding="utf-8") as f:
      self.source = f.read()

  def test_no_upstream_only_road_encode_topic(self):
    """The upstream-only name must not appear as a usable service name."""
    self.assertNotIn('"roadEncodeData"', self.source)
    self.assertNotIn("'roadEncodeData'", self.source)
    self.assertNotIn('sm["roadEncodeData"]', self.source)

  def test_no_upstream_only_vision_stream_name(self):
    self.assertNotIn("VISION_STREAM_ROAD ", self.source)
    self.assertNotIn("VisionStreamType.VISION_STREAM_ROAD", self.source)

  def test_visionipc_import_does_not_require_stream_enum_from_msgq(self):
    """msgq.visionipc only exports the client, not the stream enum."""
    self.assertIn("from msgq.visionipc import VisionIpcClient", self.source)
    self.assertNotIn("from msgq.visionipc import VisionIpcClient, VisionStreamType", self.source)

  def test_repo_root_is_on_the_import_path(self):
    self.assertTrue(os.path.isdir(os.path.join(REPO_ROOT, "openpilot")))
    self.assertIn("REPO_ROOT", self.source)


class VideoEncodingTest(unittest.TestCase):
  """The JPEG channel must produce a frame SRNav can decode."""

  def test_nv12_frame_becomes_a_jpeg_of_the_advertised_size(self):
    import numpy as np
    from PIL import Image

    width, height, stride = 64, 32, 64
    buf = type("Buf", (), {})()
    buf.width, buf.height, buf.stride = width, height, stride
    buf.uv_offset = stride * height
    y = np.full((height, stride), 120, dtype=np.uint8)
    uv = np.full((height // 2, stride), 128, dtype=np.uint8)
    buf.data = y.tobytes() + uv.tobytes()

    image = bridge._encode_road_frame(buf, Image, np)
    self.assertEqual(image.size, (bridge.VIDEO_W, bridge.VIDEO_H))

    import io
    out = io.BytesIO()
    image.save(out, "JPEG", quality=bridge.VIDEO_JPEG_QUALITY)
    payload = out.getvalue()
    self.assertTrue(payload.startswith(b"\xff\xd8"), "not a JPEG")
    header = struct.pack(">4sIIIII", bridge.VIDEO_MAGIC, len(payload), 1,
                         bridge.VIDEO_W, bridge.VIDEO_H, 0)
    self.assertTrue((header + payload).startswith(bridge.VIDEO_MAGIC))


class ForwardRoadStorageTest(unittest.TestCase):
  """The forward road cameras must not write video files any more."""

  @staticmethod
  def _encoder_blocks():
    loggerd = os.path.join(REPO_ROOT, "openpilot", "system", "loggerd", "loggerd.h")
    with open(loggerd, encoding="utf-8") as f:
      source = f.read()
    blocks = {}
    for chunk in source.split("const EncoderInfo ")[1:]:
      block = chunk.split("\n};")[0]
      name = re.search(r'publish_name = "(\w+)"', block)
      if name:
        blocks[name.group(1)] = block
    return blocks
  def test_forward_road_encoders_do_not_record(self):
    blocks = self._encoder_blocks()
    for publish_name in ("narrowRoadEncodeData", "wideRoadEncodeData"):
      self.assertIn(publish_name, blocks)
      self.assertIn(".record = false", blocks[publish_name],
                    f"{publish_name} still records video to disk")

  def test_cabin_recording_is_untouched(self):
    """Only the forward road cameras were disabled."""
    blocks = self._encoder_blocks()
    self.assertIn("cabinEncodeData", blocks)
    self.assertNotIn(".record = false", blocks["cabinEncodeData"])

  def test_announce_toggle_is_registered(self):
    params = os.path.join(REPO_ROOT, "openpilot", "common", "params_keys.h")
    with open(params, encoding="utf-8") as f:
      source = f.read()
    self.assertIn("SrnavUdpAnnounce", source)


class LauncherScriptTest(unittest.TestCase):
  """The launcher scripts have to be runnable on the device.

  A CRLF line ending makes /bin/sh reject the script outright, so the bridge
  never starts and SRNav never sees the device. The scripts in this branch
  arrived with Windows line endings; keep them from coming back.
  """

  LAUNCHERS = (
    "srnav_bridge/srnav_startup.sh",
    "srnav_bridge/srnav_bridge_watchdog.sh",
    "srnav_bridge/start_srnav_bridge.sh",
    "openpilot_toolbox/start_discovery_daemon.sh",
    "openpilot_toolbox/userinit.sh",
  )

  def test_launchers_use_unix_line_endings(self):
    for rel in self.LAUNCHERS:
      path = os.path.join(REPO_ROOT, rel)
      self.assertTrue(os.path.exists(path), f"{rel} is missing")
      with open(path, "rb") as f:
        data = f.read()
      self.assertNotIn(b"\r\n", data, f"{rel} has CRLF line endings")

  def test_launchers_parse_as_shell_scripts(self):
    for rel in self.LAUNCHERS:
      path = os.path.join(REPO_ROOT, rel)
      result = subprocess.run(["sh", "-n", path], capture_output=True, text=True)
      self.assertEqual(result.returncode, 0,
                       f"{rel} is not valid shell: {result.stderr.strip()}")

  def test_bridge_source_uses_unix_line_endings(self):
    path = os.path.join(BRIDGE_DIR, "srnav_c3_bridge.py")
    with open(path, "rb") as f:
      data = f.read()
    self.assertNotIn(b"\r\n", data)

  def test_autostart_is_wired_into_the_launcher(self):
    launcher = os.path.join(REPO_ROOT, "launch_openpilot.sh")
    with open(launcher, encoding="utf-8") as f:
      source = f.read()
    self.assertIn("srnav_bridge/srnav_startup.sh", source)


if __name__ == "__main__":
  unittest.main()
