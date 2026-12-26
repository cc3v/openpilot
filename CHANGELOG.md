spst
====
* 以 sunnypilot/sunnypilot@staging (v2026.003.000) 为基线
* 移植 dsa302010/openpilot@0814-max 与 cnb.cool/zyswht/openpilot@c3 的自定义功能
* 集成 SRNav C3 桥接、高德导航车道引导与限速、SR/HaiT AR 界面、WebUI 与 AI 工具集
* 去除前向道路摄像（fcamera.hevc / ecamera.hevc）落盘存储，保留实时流与 qcamera
* 保留 staging 快照内联子模块与控制栈

* 修复 cereal schema 序号冲突：新增的 leadTrajectoryX0/V0/X1/V1 与 deprecated 组内的
  accelBoost @40 重复，capnp 编译器会直接 abort（进程终止，try/except 拦不住），
  manager 在 import openpilot.cereal 时即死，UI 永不启动，设备卡在逗号 logo。
  这四个字段全仓库无任何引用，已删除
* amap_guidance.py 改用 raylib_nb（与全仓库 139 处一致），不再混用 cffi 版 pyray，
  避免一个进程里存在两套 raylib 运行时导致字体与纹理无法跨绑定使用
* 新增 openpilot/cereal/tests/test_schema_loads.py 与
  openpilot/selfdrive/ui/tests/test_amap_guidance.py
