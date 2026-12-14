# SH-51A 本机观察与样本范围

[返回资料目录](README.md) · [原始基线](../baselines/2026-12-12-adb.md) · [已公开实验记录](../../../lab/README.md)

这些数据来自 2026-12-12 至 12-14 的一台 docomo SH-51A。前两天的部分脱敏记录已在 `lab/`。12 月 14 日的数据来自本机工作区留存的采集报告、摘要清单及本地日志。本页公开统计与可复核的条件，不包含用户数据、唯一标识、私人目录或系统二进制文件。本次整理没有重新操作手机。

## 版本字段要连同采集环境读取

| 来源 | 读数 | 仍需分辨的部分 |
| --- | --- | --- |
| Android 正常启动 | `DOCOMO/SH-51A/SH-51A:12/S3290/03.00.06:user/release-keys` | 当前 B 槽，系统 API 31，出厂 API 29 |
| 同次运行的 Vendor | `SHARP/Banagher/Banagher:11/S3290/03.00.06:user/release-keys` | Vendor API 与 VNDK 均为 30。Vendor 与系统指纹有不同的版本字段 |
| 用户空间 fastbootd | `product=Banagher`、`version-os=11`，该界面查得的指纹带 `test-keys` | [原始报告](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/boot-modes-2026-12-12.md)记录了这项差异。既没有由此读取 A 槽文件，也没有确认 A 槽版本 |
| 启动验证 | B 槽正常启动，`locked`、`green`、SELinux Enforcing，正式版 `user` | 针对采集时构建。其他运营商和样机需单列 |

## 启动与恢复研究

| 日期 | 已观察到 | 还缺什么信息 |
| --- | --- | --- |
| 12-12 | 请求传统 Fastboot 后约 22 秒重新出现 Android。另一次进入 fastbootd，能查到双槽和分区大小。两次 Recovery 请求后分别约 17、31 秒出现 Android。[模式记录](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/boot-modes-2026-12-12.md) | 轮询间隙的状态、独立 Recovery 界面、是否存在与本机版本对应的厂商入口 |
| 12-12 | 两槽均有成功标记，剩余重试次数没有返回。[元数据 0](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/slot-edl-20261212/lpdump-0.txt)和[元数据 1](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/slot-edl-20261212/lpdump-1.txt)中 A 的布局一致，B 有差异 | 元数据列出布局，具体文件、版本和镜像哈希尚待核对。标记不能代替一次当前版本的启动记录 |
| 12-12 | 三次从运行中的 Android 进入后都识别到 9008。第二次[首包记录](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/slot-edl-20261212/edl-receive.txt)有 48 字节 Sahara HELLO。第三次可查询芯片，软件复位后仍见 9008，随后手动退出 | 分区读取、写入、选槽和旧版启动各自需要独立证据。该次测试没有传入刷机程序 |
| 12-12 至 13 | 两次关机按键尝试在主机侧未观察到 9008。[当晚记录](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/edl-qdl-20261212/README.md)与[次日核对](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/recovery-review-20261213/README.md)保留了 USB 观察、手册和服务声明 | 正常系统无法启动时能否独立到达可用的恢复环境仍待查证 |
| 12-14 | 开发者选项中的 OEM 解锁为灰色。默认与生效的限制均含 `no_oem_unlock`，许可值为 0。联网检查期间三次读取仍为 0，退出后恢复原网络设置 | 指定代理的访问有响应，不能据此推定相关系统服务完成了授权。个案是否另有运营商流程待查 |

[Android 启动与锁定说明](https://source.android.com/docs/core/architecture/bootloader/locking_unlocking)、[fastbootd 文档](https://source.android.com/docs/core/architecture/bootloader/fastbootd)和[启动验证机制](https://source.android.com/docs/security/features/verifiedboot/verified-boot)用于对照平台设计。本机没有测得旧版能否启动、降级策略或故障后如何选回 B。此前 QDL 的本地输入检查单独记在[文件台账](search.md)。

## 12 月 14 日的三种检查

| 时间与检查范围 | 当次记录 | 如何解读 |
| --- | --- | --- |
| 读取权限检查 | 普通 ADB shell 为 UID 2000。对 74 个设备节点路径的可读性检查均未通过，作为对照的 VINTF XML 可读 | 这是权限测试的样本数，未对 74 个节点逐个读取内容 |
| 14:00 实际读取 | 对 19 个物理分区路径和 5 个逻辑分区路径尝试读取，24 项均返回权限拒绝，得到 0 字节。后续标准 ADB 调试权限请求也被量产系统拒绝，UID 保持 2000 | 24 条实际读取记录与前一行有范围重叠，不应相加。没有检查用户数据分区 |
| 共享存储 | 筛出 32 个候选，10 个 ZIP 的文件目录均能列出，另 22 个归入其他类别。当次未识别 OTA 或 Android 镜像标记 | 当时没有挂载第二张存储卡。受限更新缓存不在共享存储样本里 |

物理路径记录覆盖 `boot_b`、`recovery_b`、`dtbo_b`、`vbmeta_b`、`vbmeta_system_b`、`super`、`modem_b`、`dsp_b`、`bluetooth_b`、`abl_b`、`xbl_b`、`xbl_config_b`、`tz_b`、`hyp_b`、`devcfg_b`、`aop_b`、`qupfw_b`、`splash_b` 和 `version_b`。五个逻辑路径对应下表的 B 槽目录。

## 13:46–13:50 的可读系统文件样本

| 目录 | 普通文件 | 文件字节数 | 目录数 | 符号链接 | 遇到权限拒绝的路径 |
| --- | ---: | ---: | ---: | ---: | ---: |
| system | 2,318 | 938,159,002 | 125 | 265 | 104 |
| system_ext | 1,125 | 1,719,384,128 | 186 | 6 | 22 |
| product | 1,403 | 3,125,798,214 | 257 | 0 | 19 |
| vendor | 682 | 195,952,311 | 119 | 244 | 1,837 |
| odm | 51 | 66,152,269 | 22 | 0 | 94 |
| 合计 | 5,579 | 6,045,445,924 | 709 | 515 | 2,076 |

普通文件在采集时做了两次手机端校验，并核对归档内容。2,076 个受限路径包括 2,066 个无法继续遍历的路径和 10 个可以列出但无法读取的文件。目录下还有多少对象未知，不能由这些数目换算整机覆盖率。归档保留了普通文件和链接等信息，未取得原始分区、完整扩展属性、验证树或分区签名结构。

### 能与设计资料互相对照的文件

| 功能 | 本机文件记录 | 适合追问的内容 |
| --- | --- | --- |
| 高速显示 | `system_ext/priv-app/SettingsHighSpeedDisplay_UIV2/SettingsHighSpeedDisplay_UIV2.apk` | 每应用设置与[手册](manual.md)中的选项如何对应 |
| 显示扩展 | `system/app/ShDisplayExtentionService/ShDisplayExtentionService.apk` | 省电、颜色与环境变化各在哪些条件下生效 |
| 相机 | `product/priv-app/SHCamera_Banagher/SHCamera_Banagher.apk` | 原厂拍摄、回放和第三方应用的功能差异 |
| 硬件声明 | `vendor/etc/vintf/manifest.xml` 和 `odm/etc/vintf/manifest.xml` | 哪些接口有声明，哪些另有运行时实测 |
| OTA 证书 | `system/etc/security/otacerts.zip`，见[本机证书记录](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/README.md) | 若收到候选包，可核对证书与签名来源，另需确认型号、来源版本和载荷范围 |

文件出现只能证明当时有这个文件。功能是否启用、硬件是否响应及是否能在另一套系统中工作，需要对应的运行记录。这份本地文件样本用于版本研究，没有列入原厂完整固件。
