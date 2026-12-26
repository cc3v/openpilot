# splu openpilot

基于 `sunnypilot/sunnypilot@staging`（`sunnypilot v2026.003.000` 发布快照）的最新代码与内联子模块，移植并整合了
`dsa302010/openpilot@0814-max` 与 `cnb.cool/zyswht/openpilot@c3` 相对 8 月基线的自定义功能。

## 包含的功能

- **SRNav / SR-C3 导航桥接**：`srnav_bridge/`（含 `srnav_c3_bridge.py`、启动与看门狗脚本、车道图标）、`openpilot_toolbox/`（设备发现守护进程）、`launch_openpilot.sh` 自动拉起、`SrnavUdpAnnounce` 参数
- **桥接已适配 sunnypilot 的消息与流命名**：前向道路编码话题为 `narrowRoadEncodeData`（回退 `livestreamNarrowRoadEncodeData`），本分支不发布 `liveCalibration`，VisionIPC 道路流为 `VISION_STREAM_NARROW_ROAD`。话题经 `SERVICE_LIST` 过滤后订阅，避免 `SubMaster` 因未知服务而整体失效。详见 [srnav_bridge/README.md](srnav_bridge/README.md)
- **启动脚本已修正为 Unix 行尾符**：`srnav_bridge/` 与 `openpilot_toolbox/` 的脚本此前为 CRLF，在设备上会被 `/bin/sh` 判为语法错误而无法启动，现已统一为 LF
- **高德导航车道级引导与限速**：`amap_guidance.py`、`amap_speed_limit.py`、`speed_limit_resolver.py` 注入、`SpeedLimitUI` 显示兜底、`amap_guidance` 相关 UI 与图标
- **SR / HaiT AR 定制界面**：启动图标、Experimental Mode 按钮、Home/Prime 图标、HUD 与 E2E 显示调整、`HaiT C3` 版本标识
- **WebUI 与 AI 工具集**：`webui/`（含 `srnav_adapt.js`、`extra_zh-CHS.json`、导航面板）、`ai/`（skills / tools / Web 控制台）
- **其余 8 月基线之上的自定义资源变更**（图标、字体、音效等）

## 明确不包含

- **前向道路摄像存储已去除**：`openpilot/system/loggerd/loggerd.h` 中 `main_road_encoder_info`（`fcamera.hevc`）与 `main_wide_road_encoder_info`（`ecamera.hevc`）均设置 `.record = false`，不再把前向/广角前路 HEVC 视频落盘。实时视频流（WebRTC）、`qcamera.ts`、驾驶员摄像头（`RecordFront`）与日志（rlog/qlog）不受影响。
- **保留 `sunnypilot@staging` 的内联子模块**：`panda`、`opendbc_repo`、`msgq_repo`、`rednose_repo`、`teleoprtc_repo`、`tinygrad_repo` 均为 staging 快照原样内容，未回退到 8 月内联版本。
- 8 月基线中已由上游删除的旧资源、以及已与 staging 控制栈发生深度冲突的 `long_mpc.py` / `longitudinal_planner.py` / `torque_bar.py` 改动未强行套用。

## 基线

- 基线提交：`sunnypilot/sunnypilot@staging` `ef1c2c3ece6dc3e190b350b9433eff15499a2ecd`
- 功能来源：`dsa302010/openpilot@0814-max` + `cnb.cool/zyswht/openpilot@c3`

## 自检

```bash
python3 srnav_bridge/test_srnav_bridge.py
python3 srnav_bridge/test_srnav_bridge.py
python3 openpilot/system/updated/tests/test_accepted_agnos.py
python3 openpilot/cereal/tests/test_schema_loads.py
python3 openpilot/selfdrive/ui/tests/test_amap_guidance.py
```

无需设备即可检查：桥接依赖的话题与流名在本检出中确实存在、JPEG 通道能产出可解码帧、前向道路录像确已关闭而车内摄像头未受影响、启动脚本为 Unix 行尾符且能被 `/bin/sh` 解析。
