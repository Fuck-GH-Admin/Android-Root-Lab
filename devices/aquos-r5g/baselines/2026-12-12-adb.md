# Android-Root-Lab

2026 年 12 月 12 日通过 USB ADB 采集的 Android 设备基线。连接的设备是 Sharp AQUOS R5G（NTT docomo 版，SH-51A），运行 Android 12。

## ADB 实测

### 设备与硬件

| 项目 | 实测值 |
| --- | --- |
| 制造商 / 品牌 | `SHARP` / `DOCOMO` |
| 型号 / 产品名 / 设备名 | `SH-51A` / `SH-51A` / `SH-51A` |
| 主板 / 平台 / 硬件 | `Banagher` / `kona` / `qcom` |
| SoC | `QTI SM8250`（Qualcomm Snapdragon 865） |
| CPU | 8 核。各组最高频率约为 1.805、2.419、2.842 GHz |
| CPU ABI | 主 ABI 为 `arm64-v8a`，兼容 `armeabi-v7a` 和 `armeabi` |
| GPU | Qualcomm Adreno 650。OpenGL ES 3.2，系统声明 Vulkan 1.1 |
| 内存 | `MemTotal` 为 11,932,536 KiB（约 11.38 GiB） |
| 数据卷 | F2FS，文件系统总容量 230,940,348 KiB（约 220.24 GiB） |
| 显示 | 1440 × 3168 像素，系统报告 60 Hz 和 120 Hz 模式，Android 基准密度 640 dpi |
| 电池类型 | 锂离子（`Li-ion`） |
| Android 声明的功能 | Wi‑Fi、Wi‑Fi Direct、Passpoint、Wi‑Fi RTT、蓝牙、移动通话、IMS、NFC、指纹、USB 主机和配件模式、前后摄像头及 RAW 拍摄 |
| Android 声明的传感器 | 加速度计、陀螺仪、罗盘、气压计、光线、接近和计步 |

`MemTotal` 和数据卷容量分别来自 `/proc/meminfo` 和 `df -k /data`。SoC 的商品名可查阅厂商规格。[Sharp 官方规格](https://jp.sharp/products/sh51a/spec.html)

### 系统与固件

| 项目 | 实测值 |
| --- | --- |
| Android / API | Android 12 / API 31（`REL`） |
| 出厂 API | 29（Android 10） |
| 构建 ID / 增量版本 | `S3290` / `03.00.06` |
| 构建类型 / 标签 / 变体 | `user` / `release-keys` / `Aquos-user` |
| 构建时间（UTC） | `2023-03-28T16:00:44Z` |
| 系统 / Vendor 安全补丁 | 均为 `2023-04-01` |
| 系统构建指纹 | `DOCOMO/SH-51A/SH-51A:12/S3290/03.00.06:user/release-keys` |
| Vendor 构建指纹 | `SHARP/Banagher/Banagher:11/S3290/03.00.06:user/release-keys` |
| Vendor API / VNDK / Treble | `30` / `30` / `true` |
| Linux 内核 | `4.19.125-perf`（`aarch64`） |
| 基带 | `gsm.version.baseband=1.00`，`ro.baseband=mdm` |
| Bootloader 版本字段 | `ro.bootloader=unknown` |
| 更新与分区 | A/B 更新，当前槽位 `_b`，动态分区已启用 |
| 文件系统 | `/`、`/vendor`、`/product`、`/odm` 为 ext4，`/data` 为 F2FS |

### 启动与 ADB 权限

| 项目 | 实测值 |
| --- | --- |
| Verified Boot | `ro.boot.verifiedbootstate=green` |
| Bootloader 状态 | `ro.boot.vbmeta.device_state=locked`，`ro.boot.flash.locked=1` |
| dm-verity | `ro.boot.veritymode=enforcing` |
| OEM 解锁许可属性 | `sys.oem_unlock_allowed=0` |
| 数据加密 | `ro.crypto.state=encrypted`，`ro.crypto.type=file` |
| SELinux | `Enforcing` |
| ADB | USB 连接，Shell UID 为 `2000`（`shell`），`ro.adb.secure=1` |
| 系统调试属性 | `ro.secure=1`，`ro.debuggable=0` |
| Shell 中的 `su` | `command -v su` 在当前 Shell 的 `PATH` 中未找到 `su` |

权限结论限于采集时的 ADB Shell。采集使用 ADB 1.0.41（Platform-Tools 37.0.1），全程执行只读查询。公开记录省略设备序列号等唯一标识、账号和网络标识、应用清单及用户数据。

## 官方机型规格

| 项目 | 厂商规格 |
| --- | --- |
| 上市与出厂系统 | 2020 年 3 月 25 日在日本由 NTT docomo 发售，出厂搭载 Android 10 |
| 尺寸与重量 | 约 162 × 75 × 8.9 mm，约 189 g |
| 屏幕 | 约 6.5 英寸 Pro IGZO，1440 × 3168，最高 120 Hz |
| 内存与闪存 | 12 GB LPDDR5，256 GB UFS 3.0（Write Booster），支持最高 1 TB 的 microSDXC |
| 电池与接口 | 3730 mAh，USB Type‑C，USB PD 3.0 |
| 无线与定位 | 5G、LTE、Wi‑Fi 6、蓝牙 5.1、NFC，支持 GPS、GLONASS、北斗、Galileo 和 QZSS |
| 摄像头 | 后置 48 MP 超广角、12.2 MP 主摄、12.2 MP 长焦和 ToF，前置 16.4 MP |
| 生物识别 | 指纹、面部识别 |
| 防水防尘 | IPX5 / IPX8，IP6X |

表中规格来自厂商和运营商。[Sharp 官方规格](https://jp.sharp/products/sh51a/spec.html) · [Sharp 发布公告](https://corporate.jp.sharp/news/200318-c.html) · [docomo 机型规格](https://www.docomo.ne.jp/support/product/sh51a/spec.html)

NTT docomo 的机型支持页显示，该机型已结束故障维修受理和软件更新发放。[docomo 支持页](https://www.docomo.ne.jp/support/product/sh51a/)
