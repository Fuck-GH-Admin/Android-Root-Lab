# Sharp AQUOS R5G — SH-51A

优先级 P0。目标：主力 Android 研究设备，保护原厂显示及关键硬件功能。

| 项目 | 本机只读观测（2026-12-12） |
| --- | --- |
| 制造商 / 品牌 / 型号 | SHARP / DOCOMO / SH-51A |
| 主板 / 平台 / SoC | Banagher / kona / SM8250 |
| Android / API | 12 / 31 |
| 出厂 API | 29 |
| 构建 ID / 增量版本 | S3290 / 03.00.06 |
| 安全补丁 | 系统和 Vendor 均 2023-04-01 |
| 内核 | 4.19.125-perf |
| Vendor API / VNDK | 30 / 30 |
| 启动状态 | locked / green / enforcing |
| OEM 解锁许可属性 | 0（仅为当前属性，不能单独推断永久解锁能力） |
| OTA 与分区 | A/B、动态分区、活动槽 _b |
| ADB | USB，UID 2000；PATH 未发现 su |
| 显示 | 1440 × 3168，系统报告 60/120 Hz |

- [完整本机基线](baselines/2026-12-12-adb.md)：原始公开记录，包含完整指纹、分区和官方规格。
- [官方资料](references/official.md)：厂商及运营商支持。
- [源码发布目录](references/source-releases.md)：注意公开源码包与本机 03.00.06 的差异。

[实测归档与离线复核](../../lab/README.md)包含 5 份启动状态和分区表快照、OTA 调查及 9008 测试。

## 专题资料

[按问题查阅资料集](research/README.md)。查屏幕与相机时可并读[设计资料](research/hardware.md)、[说明书](research/manual.md)和[社区测试](research/community.md)。查系统版本时可对照[年表](research/updates.md)、[检索词与渠道](research/queries.md)、[文件来源](research/search.md)和[本机观察](research/observations.md)。

## 待确认

原厂完整恢复渠道、当前固件对应源码、官方设备解锁能力、实际屏幕/HDR/刷新率表现、第三方系统兼容性。本机 Root、永久权限和自定义 ROM 均未验证。不同运营商机型不能直接互相替代。
