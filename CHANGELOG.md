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

* 修复 cereal schema 序号冲突：新增的 leadTrajectoryX0/V0/X1/V1 与 deprecated 组内的
  accelBoost @40 重复，capnp 编译器会直接 abort（进程终止，try/except 拦不住），
  manager 在 import openpilot.cereal 时即死，UI 永不启动，设备卡在逗号 logo。
  这四个字段全仓库无任何引用，已删除
* amap_guidance.py 改用 raylib_nb（与全仓库 139 处一致），不再混用 cffi 版 pyray，
  避免一个进程里存在两套 raylib 运行时导致字体与纹理无法跨绑定使用
* 新增 openpilot/cereal/tests/test_schema_loads.py 与
  openpilot/selfdrive/ui/tests/test_amap_guidance.py

* get_build_metadata 在既无 build.json 又无 .git 时直接抛异常。解压安装的
  目录属于这种情况，manager 在 import 期就死掉，设备卡在逗号 logo。
  改为回退到树内的 version.h 与 CHANGELOG.md，只有 git 坐标未知
* 新增 openpilot/common/tests/test_build_metadata.py

* 补齐预编译产物：原先本分支不含 openpilot/common/libparams_c.so 等构建产物。
  params.py 在模块级用 ctypes.CDLL 加载它，缺失时 import openpilot.common.params
  直接失败，manager 在 import 期就死，设备卡在逗号 logo。产物取自同基线的 spst，
  两者 cereal 的 log.capnp / custom.capnp / services.py / params_keys.h 哈希一致
