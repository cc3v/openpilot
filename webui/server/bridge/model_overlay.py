"""Project modelV2 lane/path overlay for the 5080 web canvas.

The webuid process has no EGL/raylib context. Constructing the normal
AugmentedRoadView/ModelRenderer widgets therefore failed with
"Failed to initialize EGL" and returned no lanes. Use the same numpy
projection methods on minimal state and compute the ROAD_CAM frame transform
directly, without creating a GL window or touching the onroad UI process.
"""

from __future__ import annotations

import os
import types
from typing import Any


def _empty(w: int, h: int) -> dict[str, Any]:
  return {"ok": True, "width": w, "height": h, "lanes": [], "edges": [], "path": [], "leads": [], "experimental": False}


def _flat_poly(points: Any) -> list[list[float]]:
  if points is None or points.size == 0:
    return []
  return [[float(x), float(y)] for x, y in points.reshape(-1, 2)]


def snapshot_model_overlay(width: int = 1600, height: int = 900) -> dict[str, Any]:
  if os.environ.get("WEBUI_DEV_PC") == "1":
    return _mock_overlay(width, height)

  try:
    import numpy as np
    from openpilot.cereal import log
    from openpilot.common.transformations.camera import DEVICE_CAMERAS, view_frame_from_device_frame
    from openpilot.common.transformations.orientation import rot_from_euler
    from openpilot.selfdrive.locationd.calibrationd import HEIGHT_INIT
    from openpilot.selfdrive.ui.onroad.model_renderer import CLIP_MARGIN, ModelPoints, ModelRenderer
    from openpilot.selfdrive.ui.ui_state import ui_state

    ui_state.update()
    if not ui_state.started:
      return _empty(width, height)

    sm = ui_state.sm
    if not sm.valid.get("modelV2") or sm.recv_frame["modelV2"] < ui_state.started_frame:
      return _empty(width, height)

    device_camera = DEVICE_CAMERAS[("tici", "ar0231")]
    if sm.seen.get("roadCameraState") and sm.seen.get("deviceState"):
      try:
        device_camera = DEVICE_CAMERAS[(str(sm["deviceState"].deviceType), str(sm["roadCameraState"].sensor))]
      except Exception:
        pass

    calib = sm["liveCalibration"]
    view_from_calib = view_frame_from_device_frame.copy()
    if (sm.valid.get("liveCalibration") and len(calib.rpyCalib) == 3
        and calib.calStatus == log.LiveCalibrationData.Status.calibrated):
      view_from_calib = view_frame_from_device_frame @ rot_from_euler(calib.rpyCalib)

    # The 5080 page paints the WebRTC road video with CSS object-fit: cover
    # and no minimum zoom or calibrated translation. Match that transform
    # exactly here. The native UI's 1.1 zoom floor and vanishing-point offset
    # are applied to its camera too, but CSS centers the video; reusing those
    # terms for the web canvas made the carpet drift when the page was embedded
    # in a smaller window (for example 1232x988).
    intrinsic = device_camera.fcam.intrinsics
    calib_transform = intrinsic @ view_from_calib
    w, h = float(width), float(height)
    cx, cy = intrinsic[0, 2], intrinsic[1, 2]
    zoom = max(w / (2 * cx), h / (2 * cy), 0.001)
    video_transform = np.array([
      [zoom, 0.0, w / 2 - cx * zoom],
      [0.0, zoom, h / 2 - cy * zoom],
      [0.0, 0.0, 1.0],
    ])

    rect = types.SimpleNamespace(x=0.0, y=0.0, width=w, height=h)
    mr = ModelRenderer.__new__(ModelRenderer)
    mr._lane_line_probs = np.zeros(4, dtype=np.float32)
    mr._road_edge_stds = np.zeros(2, dtype=np.float32)
    mr._lane_lines = [ModelPoints() for _ in range(4)]
    mr._road_edges = [ModelPoints() for _ in range(2)]
    mr._path = ModelPoints()
    mr._lead_vehicles = []
    mr._path_offset_z = float(calib.height[0]) if calib.height else float(HEIGHT_INIT[0])
    try:
      mr._camera_offset = float(ui_state.params.get("CameraOffset", return_default=True)) if getattr(ui_state, "active_bundle", False) else 0.0
    except Exception:
      mr._camera_offset = 0.0
    mr._experimental_mode = False
    mr._car_space_transform = (video_transform @ calib_transform).astype(np.float32)
    mr._transform_dirty = True
    mr._clip_region = types.SimpleNamespace(x=-CLIP_MARGIN, y=-CLIP_MARGIN,
                                            width=w + 2 * CLIP_MARGIN, height=h + 2 * CLIP_MARGIN)
    mr._rect = rect

    model = sm["modelV2"]
    mr._update_raw_points(model)
    path_x = mr._path.raw_points[:, 0]
    if path_x.size == 0:
      return _empty(width, height)
    lead = sm["radarState"].leadOne if sm.valid.get("radarState") else None
    mr._update_model(lead, path_x)

    lanes = []
    for i, lane in enumerate(mr._lane_lines):
      lanes.append({
        "prob": float(mr._lane_line_probs[i]),
        "polygon": _flat_poly(lane.projected_points),
      })
    edges = []
    for i, edge in enumerate(mr._road_edges):
      edges.append({
        "std": float(mr._road_edge_stds[i]),
        "polygon": _flat_poly(edge.projected_points),
      })
    return {
      "ok": True,
      "width": width,
      "height": height,
      "lanes": lanes,
      "edges": edges,
      "path": _flat_poly(mr._path.projected_points),
      "leads": [],
      "experimental": bool(sm["selfdriveState"].experimentalMode),
      "rainbow": bool(getattr(ui_state, "rainbow_path", False)),
    }
  except Exception as exc:
    return {"ok": False, "error": str(exc), **_empty(width, height)}


def _mock_overlay(w: int, h: int) -> dict[str, Any]:
  """Perspective lane curves for PC preview."""
  cx = w * 0.5
  lanes = []
  for offset, prob in [(-0.12, 0.85), (-0.04, 0.9), (0.04, 0.9), (0.12, 0.85)]:
    pts = []
    for t in range(0, 101, 5):
      y = h * (1 - t / 100)
      x = cx + offset * w * (1 - t / 100) * 0.8
      pts.extend([x, y, x + 20, y])
    lanes.append({"prob": prob, "polygon": []})
    center = [[cx + offset * w * (1 - t / 100) * 0.8, h * (1 - t / 100)] for t in range(0, 101, 4)]
    lanes[-1]["center"] = center

  path = [[cx, h * 0.95], [cx, h * 0.55], [cx, h * 0.25]]
  return {
    "ok": True,
    "width": w,
    "height": h,
    "lanes": lanes,
    "edges": [],
    "path": path,
    "leads": [],
    "experimental": True,
    "rainbow": True,
    "dev_pc": True,
  }
