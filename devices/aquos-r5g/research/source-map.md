# 从 03.00.02 公开源码查 R5G 的硬件设计

[返回资料目录](README.md) · [原厂说明](hardware.md) · [社区设备树](community.md) · [13 个发布条目](../references/source-releases.md)

本页只做源码阅读。样本来自[夏普 SH-51A 公开目录](https://k-tai.sharp.co.jp/support/developers/oss/sh51a/index.html)中的 `SH-51A_030002.tar.gz`。[归档副本](https://github.com/Fuck-GH-Admin/Android-Root-Lab/releases/tag/sh51a-03.00.02-source)和[文件摘要](search.md)用于复核。行号仅适用于这份归档。当前实机运行 03.00.06，尚未获得能将两个构建逐文件对应的材料。

以下路径均以 `SH-51A_030002/LINUX/android/kernel/msm-4.19/` 为起点。`Makefile` 第 2–4 行给出的版本为 4.19.125。下文将 `arch/arm64/configs/vendor/banagher_defconfig` 简称为“默认配置”，其 SHA-256 为 `c2a1574843eb60dced0259a81c661282a794dd18be9c3bb81ff630e3a4d81d1c`。默认配置是源码中提供的选项，实际发布构建还可能合并其他配置。

## 沿配置查显示路径

| 源文件与行号 | 读到的关系 |
| --- | --- |
| 默认配置第 35–36、622 行 | 同时选择 `ARCH_BANAGHER`、`ARCH_KONA` 与 `SHARP_DISPLAY`。这与本机报告的 Banagher 主板名和 kona 平台名相互印证 |
| `techpack/display/Makefile` 第 4–10、29–32 行 | Kona 分支引入平台显示配置，Banagher 分支另外引入 `sharpdms.conf` 与 `sharpdmsconf.h` |
| `techpack/display/config/konadisp.conf` 第 1–5 行、`sharpdmsconf.h` 第 1 行 | 前者列出 MSM DRM、DSI 与 DP 相关选项，后者定义 `CONFIG_SHARP_DISPLAY_DMS_CUST` |
| `techpack/display/msm/Makefile` 第 122–133 行 | 显示定制选项关联检测、通知、驱动模式、峰值亮度、校色和 oneshot 等对象。文件名可用于追读，实际行为还受代码分支影响 |
| `include/uapi/drm/sharp_drm.h` 第 40–50 行 | 存在 30、60、120 三个基础常量。默认值为 60，Banagher 或 Recoa 分支的最大值为 120。基础常量的集合不等同于 Android 对应用列出的可选模式 |
| `techpack/display/msm/dsi/dsi_drm.c` 第 58–68、131–140 行 | 夏普显示定制启用的普通路径中，一个转换方向用最大基础值设置 DSI 时序的刷新率字段，反向转换则从 `h_skew` 取 DRM 模式的 `vrefresh`。比较两个层级的刷新率数据时，需要先注明变量和转换方向 |

### 如何看待源码里的 1 Hz 和 120 Hz

[研发访谈](https://blog.jp.sharp/2020/07/08/23872/)提到静态内容可降低面板驱动频率。[本机基线](../baselines/2026-12-12-adb.md)读到 Android 模式为 60 和 120 Hz。源码中还有两处易误读的条件。

1. `techpack/display/Makefile` 第 41–45 行在 `ARCH_CHARA` 条件下引入 `sharp1hz.conf` 和 `sharp1hzconf.h`。这个具体引用只能直接说明 Chara 分支的配置，无法据此确定 Banagher 的静态省电具体实现位置。
2. `techpack/display/msm/sharp/drm_drive_mode.c` 第 64–95 行的两套表由 `CONFIG_ARCH_RECOA` 分开。表内出现的 120 Hz 项属于 Recoa 条件块。解释 Banagher 的最高频率时，前表中的公共头文件有直接的机型条件。

还需把原厂说明、面板控制、内核时序字段和应用帧时间分层比对。当前没有取得这块屏幕进入低频状态时的独立测量记录。

## 其他子系统的入口

| 主题 | 03.00.02 代码位置 | 可继续比对的资料 |
| --- | --- | --- |
| 电池 | 默认配置第 53、620 行，`drivers/misc/Makefile` 第 70 行，`drivers/misc/shbatt/Makefile` 第 2 行 | 电池模块和电源日志对象，另对照厂商并行充电说明。仅从模块名无法判断充电 IC 的实际工作状态 |
| 传感器 | 默认配置第 656 行，`drivers/misc/shsensor_hub/Makefile` 第 1–2 行，`ml630q790_Banagher/Makefile` 第 8 行起 | 指向带机型名的传感器目录，能继续查找批量上报、加速度、陀螺仪与方向等实现，与 Android 枚举的传感器比对 |
| 触控 | 默认配置第 703–711 行，`drivers/input/touchscreen/` 下存在多个系列的驱动目录 | 先区分配置选择、目录中包含的其他驱动和实机装配，再对照社区触控采样设置 |
| 触觉反馈和指纹 | 默认配置第 219、614 行 | 含夏普定制相关选项，可与[手册](manual.md)的指纹、交互设置并读。具体器件批次需要样机资料 |
| 电视与外设 | 默认配置第 623、746 行 | 可检索电视调谐器模块和 USB 控制器定制项，对照 docomo 的电视接收与接口规格 |

以上行号指向公开归档内的文本。没有启动内核或整机编译，没有将任何文件装入设备。
