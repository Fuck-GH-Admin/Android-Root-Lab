# 固件检索台账与候选文件

[返回资料目录](README.md) · [检索词和访问记录](queries.md) · [更新年表](updates.md) · [本机证据](observations.md)

检索期为 2026-12-12 至 12-14。目标为 docomo SH-51A 原厂完整软件。`S3290 / 03.00.06` 对应本台手机，另查旧版 `03.00.02`。两者单独登记。这里的“未命中”指在写明的日期、页面或查询范围内没有识别出匹配文件。

## 先分清找到的是什么

| 对象 | 可核对的证据 | 尚需另证的部分 |
| --- | --- | --- |
| 本机分区副本 | 设备构建、槽位、源分区及字节数、完整读取记录与校验值 | 哪些分区被覆盖、能否保持采集一致性及如何恢复 |
| 原厂完整 OTA | 包内目标机型、构建、来源、完整性、签名及载荷清单 | [完整与增量 OTA](https://source.android.com/docs/core/ota/tools)对源版本要求不同。完整 OTA 覆盖哪些分区也需要读实际清单 |
| 原厂维修或恢复包 | 适用设备、所含镜像、厂商说明、恢复工具和版本条件 | 唯一设备数据与用户数据的处理、可否降级及其适用环境 |
| 增量 OTA | 已知起始和目标构建、包元数据、相应前置版本 | 是否另有完整包以及对应的基线 |
| 源码、驱动、配置、手册、普通系统文件 | 各自的来源、范围与版本 | 这些材料可用于研究设计和比对差异，整机恢复信息另列 |

截至本轮，尚未取得同时能核对机型、版本和覆盖范围的原厂完整包。下面保留已找到的实物与各渠道的访问情况。

## 运营商和厂商

| 来源 | 实际取得的信息 | 后续可补充的证据 |
| --- | --- | --- |
| [docomo 机型支持](https://www.docomo.ne.jp/support/product/sh51a/)与[旧更新专页](https://www.docomo.ne.jp/support/product_update/sh51a/index.html) | 机型页提供当前支持说明。此前访问旧地址跳到通用更新列表 | 未来页面变化、特定服务计划或针对具体版本的新通知 |
| [2023-06-04 公告存档](https://web.archive.org/web/20230604174709/https://www.docomo.ne.jp/support/product_update/sh51a/index.html) | 读到 `03.00.06` 和四个旧构建号，更新从手机端进行。存档正文中未识别出整包直链 | 其他历史时间点的附件、引用页和独立镜像 |
| [docomo 简明操作 PDF](https://www.docomo.ne.jp/binary/pdf/support/product_update/sh51a/sh51a_software_device.pdf)与[另一版流程 PDF](https://www.docomo.ne.jp/binary/pdf/support/product_update/sh51a/sh51a_software.pdf) | 更新入口和界面步骤。第一份文件的校验值见[外部文件表](../../../lab/EXTERNAL.sha256) | [实机菜单和联网观察](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/ota-network-20261212-213214/README.md)提供了另一个层次的证据 |
| [夏普预装内容](https://k-tai.sharp.co.jp/support/d/sh51a/prein/index.html) | 列出 Dolby 演示视频 | 预装内容与系统更新分别登记 |
| [夏普恢复软件页面](https://k-tai.sharp.co.jp/support/developers/driver/upgrade.html) | 既有核查对应 JN-DK01。另存的 `usb_driver_SHARP_r18.5.zip` 为电脑端驱动 | 如有明确写出 SH-51A 的版本，另记支持表与发布说明 |
| [夏普开源目录](https://k-tai.sharp.co.jp/support/developers/oss/sh51a/index.html) | 13 个 GPL/LGPL 发布条目，详见[逐版清单](../references/source-releases.md) | 同号源码和整机发行文件分别查找 |

## OTA 索引与服务响应

[12 月 12 日的联网记录](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/ota-network-20261212-213214/README.md)保存了手机界面、测试条件和匿名构建查询结果。手机在恢复网络连通后显示当时已是最新版本，检查时间刷新，未出现下载入口。该次检查的起点是 `03.00.06`。

| 查询对象 | 结果 | 取样限制 |
| --- | --- | --- |
| [OTAChecker](https://otachecker.com/devices/SHARP) | 检查 SHARP、DOCOMO 条目时未命中 SH-51A | 网站收录范围和更新时间未独立核验 |
| [mouseos 的 Sharp 目录](https://github.com/mouseos/ota-archive/tree/main/OTA/Google/sharp)和 [docomo 历史目录](https://github.com/mouseos/ota-archive/tree/9c64bf477178422e99ac36cd7c78d0a56d0b3197/OTA/Google/docomo) | 本轮目录核查未命中 | 仓库收录与服务端实际分发是两个观察对象 |
| 主机上两次旧版本参数查询 | 两个域名分别返回 HTTP 200，`statsOk=true`，无更新地址 | **查询使用的旧版构建 ID 借用了本机 03.00.06 的值，构建时间填了 0。** `03.00.02` 真实指纹和构建时间仍待核对，旧版真机响应未知 |
| 主机上一次本机版本参数查询 | HTTP 200，`statsOk=true`，无更新地址 | 本轮使用 `03.00.06` 的参数，响应只代表当次请求 |
| [Android Dumps 的 Sharp 目录](https://dumps.tadiphone.dev/dumps/sharp/) | 早先的 aquos 项目检查未读到可用 Git 引用。后来查 Banagher 的项目接口返回 404 | 目录可见性、索引接口与项目实际内容分别待查 |

[Android A/B 更新说明](https://source.android.com/docs/core/ota/ab)介绍流式更新。手机共享存储、受限缓存和网络服务是三个不同范围。本机共享存储的候选数与检查方法见[实机观察](observations.md)。

## 两份容易混淆的候选文件

### 03.00.02 的夏普公开归档

文件 `SH-51A_030002.tar.gz` 共 229,225,848 字节。[项目 Release](https://github.com/Fuck-GH-Admin/Android-Root-Lab/releases/tag/sh51a-03.00.02-source)保存源码和校验清单。[代码路径索引](source-map.md)列出显示、触控等相关配置。[首次检查](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.02/README.md)与本轮复核使用相同 SHA-256。

`adf54e724114fcd18d5abd630b7d1d865fa49c3ed78bdeac61f8c4c6615b3ea3`

- 归档的 80,319 个条目包括 74,612 个普通文件、5,653 个目录和 54 个链接。另检查两份内嵌 ZIP 格式文件中的 115 个普通文件。
- 19 个名称带 `.img.bz2` 的文件位于 e2fsprogs 的 blkid 测试目录。两处 ext 文件系统特征和一处 GPT 特征也来自测试数据。文件名与常见文件头检查未发现匹配的手机分区镜像、OTA 载荷或安装清单。
- 顶层目录为 art、external、kernel、libcore、system、vendor。内核含 `banagher_defconfig`，vendor 下可见高通开源音频和数据内核代码。这一份目录没有找到 Android 整机环境入口 `build/envsetup.sh`、`frameworks/base`、`device/sharp`、`vendor/sharp`、`AndroidProducts.mk` 或 `BoardConfig.mk`。本轮只核对目录，未启动编译。
- **记录更正**　早先曾将文件解析写成“离线试刷”。实际 QDL 在读取输入格式或安装清单时返回 1。只有工具自带的模拟数据进入模拟刷写阶段。没有对 SH-51A 固件执行试刷，未测得降级结果。[QDL 使用说明](https://github.com/qualcomm/qdl/tree/eff21f22b6e30a65acf37913b4648eb349961d1c)区分模拟和连接设备两种情形。

### 社区预编译目录里的 dtbo

[固定版本的预编译目录](https://github.com/Ruyue-Kinsenka/android_device_sharp_Banagher-prebuilt/tree/3012021d02c1ddbe5ae2566938e77ac048af9722)含 `dtbo.img`，早先检查记录为 25,165,824 字节，SHA-256 如下。

`c5d33999b39f887ffe31e94fcbd730ed4c54dbc1c5cbfbcec3502b729c846c74`

文件内读到 `SHARP/Banagher/Banagher:11/S1013/02.00.00:user/release-keys`。目录里的内核编译于 2021 年 11 月。该文件长度和本台 dtbo 分区相符，构建字符串却与本机 `S3290 / 03.00.06` 不同。将它保留为社区历史样本。其余文件的具体归属仍可分别核对。

## 联系渠道也是待查资料

[夏普机型页](https://k-tai.sharp.co.jp/support/d/sh51a/index.html)把产品和维护咨询指向运营商。[docomo 多语种电话说明](https://www.docomo.ne.jp/english/support/inquiry/)列出日本境内 docomo 手机 `15770` 和固定电话等 `0120-005-250`，含中文，全年日本时间 09:00–20:00。[境内外咨询页](https://www.docomo.ne.jp/english/service/world/seek-information/index.html)分开列出日本境内和海外场景。中文接听范围、转接后的语言及从海外拨入的适用性仍待确认。

[夏普中国](https://www.sharp.cn/)的综合热线为 `400-898-1818`，未核实是否受理日版手机。上述内容只记录查询到的渠道。本轮没有拨打电话、发出邮件或发布求助，未收到厂商针对整机镜像、维修服务或解锁政策的个案答复。
