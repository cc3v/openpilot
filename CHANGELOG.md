star
====
* 以 StarPilotHQ/StarPilot@testing (5cad5f5b) 为基线
* 集成 SRNav C3 桥接、openpilot_toolbox、WebUI 与 AI 工具集
* 集成高德导航车道级引导与限速读取模块
* 去除前向道路摄像（fcamera.hevc / ecamera.hevc）落盘存储
* 保留 StarPilot 原生 UI、限速系统、控制栈与子模块版本

* amap_guidance.py 改用 raylib_nb（与全仓库 139 处一致），不再混用 cffi 版 pyray，
  避免一个进程里存在两套 raylib 运行时导致字体与纹理无法跨绑定使用
* 新增 openpilot/cereal/tests/test_schema_loads.py 与
  openpilot/selfdrive/ui/tests/test_amap_guidance.py
