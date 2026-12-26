# SRNav C3 bridge (StarPilot `starlu` branch)

This branch carries StarPilot's `testing` tree plus the SRNav C3 read-only
bridge and its autostart files. The forward road cameras no longer store
video on the device, and the bridge forwards the live road video to SRNav
instead.

## Forward road video storage is off

`openpilot/system/loggerd/loggerd.h` marks the two forward road encoders
with `.record = false`:

| Encoder | Publish name | File written before | Now |
| --- | --- | --- | --- |
| narrow road | `narrowRoadEncodeData` | `fcamera.hevc` | not written |
| wide road | `wideRoadEncodeData` | `ecamera.hevc` | not written |

The cabin camera is untouched and still records `dcamera.hevc`. Setting
`.record = false` only stops the file write: the encoders keep publishing
their cereal stream, which is exactly what the bridge forwards to SRNav.
Route logs therefore carry the model data without the forward road footage.

## Bridge protocol

Read-only; no vehicle control code.

| Transport | Port | Content |
| --- | --- | --- |
| UDP | 48610 | discovery: replies `SRC3_HERE_V1 {...}` to `SRC3_DISCOVER_V1` (unicast to the sender IP) |
| UDP | 48614 | active announce: broadcasts `SRC3_HERE_V1` to the subnet and limited broadcast while wlan0 has an IP, until the client answers `SRC3_SEEN_V1` |
| UDP | 48615 | inbound Amap guidance from SRNav, stored in `amap_nav.json` |
| TCP | 48611 | newline-delimited JSON, latest-only 20 Hz frames from cereal `modelV2`/`carState`/`deviceState` |
| TCP | 48612 | JPEG road video, 1280x802, encoded from camerad's VisionIPC road stream |
| TCP | 48613 | hardware HEVC road video, 1928x1208, forwarded from the encoderd stream |

The UDP 48614 announce exists because the SRNav client may already be
listening before the device gets its WiFi address; without the broadcast the
client has to fall back to probing 48610. The announce can be switched off
with the `SrnavUdpAnnounce` parameter (default on).

## StarPilot adaptation

The upstream C3 branch and StarPilot disagree on three names. The bridge
resolves each of them against the running build instead of hard-coding one,
so the same file works on both:

| | Upstream C3 | StarPilot |
| --- | --- | --- |
| forward road encoder topic | `roadEncodeData` | `narrowRoadEncodeData` (fallback `livestreamNarrowRoadEncodeData`) |
| live camera calibration | `liveCalibration` | not published; the calibration block is simply omitted |
| VisionIPC road stream | `VISION_STREAM_ROAD` | `VISION_STREAM_NARROW_ROAD` |

A `SubMaster` raises on a service the build does not publish, and
`msgq.visionipc` exports the client but not the stream enum. Both are
handled inside the bridge: topics are filtered through
`openpilot.cereal.services.SERVICE_LIST`, and the stream id comes from
`openpilot.cereal.visionipc`.

The bridge imports the `openpilot` package from the checkout it lives in, so
a branch installed over a reflash restores a matching bridge.

## Autostart

On boot `launch_openpilot.sh` runs `srnav_bridge/srnav_startup.sh`, which
starts `srnav_bridge/srnav_bridge_watchdog.sh`; the watchdog restarts the
bridge if it exits. The C3 discovery daemon under `openpilot_toolbox/` is
started from the same place, preferring the repo-local copy over the legacy
`/data/openpilot_toolbox/` path. WiFi credentials are intentionally not in
the repository.

Runtime logs are written next to the scripts (`bridge.log`, `watchdog.log`,
git-ignored).

## Tests

`python3 srnav_bridge/test_srnav_bridge.py` checks, without a device, that
the topic and stream names the bridge uses exist in this checkout, that the
JPEG channel produces a decodable frame, and that the forward road encoders
really have recording turned off while the cabin camera keeps it.
