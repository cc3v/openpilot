spst
====
* 以 sunnypilot/sunnypilot@staging (v2026.003.000) 为基线
* 移植 dsa302010/openpilot@0814-max 与 cnb.cool/zyswht/openpilot@c3 的自定义功能
* 集成 SRNav C3 桥接、高德导航车道引导与限速、SR/HaiT AR 界面、WebUI 与 AI 工具集
* 去除前向道路摄像（fcamera.hevc / ecamera.hevc）落盘存储，保留实时流与 qcamera
* 保留 staging 快照内联子模块与控制栈
