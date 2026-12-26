starlu
====
* 以 StarPilotHQ/StarPilot@testing (5cad5f5b) 为基线
* 集成 SRNav C3 桥接、openpilot_toolbox、WebUI 与 AI 工具集
* 集成高德导航车道级引导与限速读取模块
* 去除前向道路摄像（fcamera.hevc / ecamera.hevc）落盘存储
* 保留 StarPilot 原生 UI、限速系统、控制栈与子模块版本

相对 stlu 的增量
* SRNav 桥接适配 StarPilot 的消息与流命名：narrowRoadEncodeData（回退
  livestreamNarrowRoadEncodeData）、无 liveCalibration、VISION_STREAM_NARROW_ROAD；
  话题经 SERVICE_LIST 过滤后订阅，避免 SubMaster 因未知服务而整体失效
* agnos_init 认设备上已有的 AGNOS 版本：版本在接受列表内时直接放行，不再进入
  更新死循环（StarPilot 原有的 AGNOS_UPDATE_POLICY=retain 只对非 tici/tizi/mici
  硬件生效，标准 comma 硬件上仍会卡在更新循环里）
* overlay 更新要求存在 .git：手动安装（分支压缩包 / 解压副本）的目录没有 git
  历史可比对，被 staged overlay 换掉等于悄悄撤销安装
* 新增 openpilot/system/updated/tests/test_accepted_agnos.py

* amap_guidance.py 改用 raylib_nb（与全仓库 139 处一致），不再混用 cffi 版 pyray，
  避免一个进程里存在两套 raylib 运行时导致字体与纹理无法跨绑定使用
* 新增 openpilot/cereal/tests/test_schema_loads.py 与
  openpilot/selfdrive/ui/tests/test_amap_guidance.py

本分支相对上一版的修正
* agnos_init 在"版本可接受"分支里提前 return 0，会跳过 StarPilot 特有的
  "Add missing USB rules for C3's internal Panda" 段落。C3 的内部 Panda 走
  USB，缺了 udev 规则就打不开，openpilot 随之起不来。改为 if/else 结构，
  跳过 AGNOS 更新的同时继续执行后续的权限设置
* get_build_metadata 在既无 build.json 又无 .git 时直接抛异常。解压安装的
  目录属于这种情况，manager 在 import 期就死掉，设备卡在逗号 logo。
  改为回退到树内的 version.h 与 RELEASES.md，只有 git 坐标未知
* 新增 openpilot/common/tests/test_build_metadata.py

* 补齐预编译产物：原先本分支只带 15 个构建产物，openpilot/common/libparams_c.so
  与 openpilot/cereal/libcereal.a 等都不在其中。params.py 在模块级用 ctypes.CDLL
  加载 libparams_c.so，缺失时 import openpilot.common.params 直接失败，manager 在
  import 期就死，设备卡在逗号 logo。产物取自同基线的 star 分支，两者 cereal 的
  log.capnp / custom.capnp / services.py / params_keys.h 哈希一致
