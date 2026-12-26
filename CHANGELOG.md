smnav
=====
* 以 sunnypilot/sunnypilot@master 为基线
* 移植 dsa302010/openpilot@0814-max 与 cnb.cool/zyswht/openpilot@c3 的自定义功能
* 集成 SRNav C3 桥接、高德导航车道引导与限速、SR/HaiT AR 界面、WebUI 与 AI 工具集
* 去除前向道路摄像（fcamera.hevc / ecamera.hevc）落盘存储，保留实时流与 qcamera
* 保留 master 最新子模块版本

本分支相对上一版的修正
* cereal schema 序号冲突：LongitudinalPlan 新增的 leadTrajectoryX0/V0/X1/V1 与
  deprecated 组内的 accelBoost @40 重复。capnp 的 group 与父 struct 共享序号
  空间，编译器直接 abort（进程终止，try/except 拦不住），manager 在 import
  openpilot.cereal 时即死，UI 永不启动，设备卡在逗号 logo。这四个字段全仓库
  无任何引用，已删除
* 删除 .lfsconfig：它把 LFS 端点指向需要认证的 huggingface，任何推送都会被
  LFS 认证挡住。其余分支均无此文件
* SRNav 桥接适配 sunnypilot 的消息与流命名：narrowRoadEncodeData（回退
  livestreamNarrowRoadEncodeData）、无 liveCalibration、VISION_STREAM_NARROW_ROAD；
  话题经 SERVICE_LIST 过滤后订阅，避免 SubMaster 因未知服务而使发布线程整体失效
* amap_guidance.py 改用 raylib_nb，不再混用 cffi 版 pyray
* overlay 更新要求存在 .git；get_build_metadata 在既无 build.json 又无 .git 时
  回退到树内的 version.h 与 CHANGELOG.md，不再让 manager 在 import 期抛异常
* 新增 openpilot/cereal/tests/test_schema_loads.py、
  openpilot/common/tests/test_build_metadata.py、
  openpilot/selfdrive/ui/tests/test_amap_guidance.py、
  srnav_bridge/test_srnav_bridge.py

安装注意
* 本分支沿用上游 sunnypilot 的子模块结构，opendbc_repo、msgq_repo、panda、
  rednose_repo、teleoprtc_repo、tinygrad_repo 是 git submodule。cereal 的 schema
  需要 opendbc_repo 里的 car.capnp，所以克隆后必须执行
  git submodule update --init --recursive，否则这些目录为空、schema 无法编译，
  设备同样起不来。其余分支（star/stlu/starlu/spst/splu）已把子模块内容随仓库
  分发，不受此限制

* 补齐预编译产物：原先本分支不含 openpilot/common/libparams_c.so 等构建产物。
  params.py 在模块级用 ctypes.CDLL 加载它，缺失时 import openpilot.common.params
  直接失败，manager 在 import 期就死，设备卡在逗号 logo。产物取自同基线的 spst，
  两者 cereal 的 log.capnp / custom.capnp / services.py / params_keys.h 哈希一致。
  msgq_repo、panda、rednose_repo 里的产物仍在各自的子模块中，需要
  git submodule update --init --recursive 才会就位
* 补上 prebuilt 标记：launch_chffrplus.sh 用它决定是否在设备上跑 scons 构建
  （if [ ! -f "$DIR/prebuilt" ]; then ./build.py; fi）。设备上通常没有交叉编译
  环境，没有这个标记时会在 manager 启动前卡在构建步骤。其余分支都带此标记
