splu
====
* 以 sunnypilot/sunnypilot@staging (v2026.003.000, ef1c2c3ec) 为基线
* 移植 dsa302010/openpilot@0814-max 与 cnb.cool/zyswht/openpilot@c3 的自定义功能
* 集成 SRNav C3 桥接、高德导航车道引导与限速、SR/HaiT AR 界面、WebUI 与 AI 工具集
* 去除前向道路摄像（fcamera.hevc / ecamera.hevc）落盘存储，保留实时流与 qcamera
* 保留 staging 快照内联子模块与控制栈

本分支相对既有 spst 的修正
* SRNav 桥接适配 sunnypilot 的命名：前向道路编码话题为 narrowRoadEncodeData
  （回退 livestreamNarrowRoadEncodeData），本分支不发布 liveCalibration，
  VisionIPC 道路流为 VISION_STREAM_NARROW_ROAD；话题经 SERVICE_LIST 过滤后订阅，
  避免 SubMaster 因未知服务而使发布线程整体失效
* 修正 srnav_bridge/ 与 openpilot_toolbox/ 启动脚本的 CRLF 行尾符：
  CRLF 会让 /bin/sh 直接判定语法错误，桥接与发现守护进程在设备上无法启动
* 新增 srnav_bridge/test_srnav_bridge.py，覆盖话题解析、JPEG 编码、
  前向录像关闭状态与脚本可执行性
