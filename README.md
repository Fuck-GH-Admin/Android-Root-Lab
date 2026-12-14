# Android Root Lab

面向自有 Android 设备的系统研究与改造项目。目标是获得可维护、可恢复、可验证的实验环境，以夏普 AQUOS R5G 为主力、华为 P20 Pro 为备选；兼顾权限管理、系统定制、隐私研究和原厂硬件功能。

## 项目初衷

AQUOS R5G 的独特价值，在于它搭载了一块如今已十分罕见的高规格 Pro IGZO LCD 屏幕。

**我们真正希望实现的，不只是 Root，而是在完整保留 Pro IGZO 显示功能的前提下，摆脱已经停止维护的原厂系统，让这台设备重新拥有被持续维护的可能。**

硬件的生命，不应止于厂商软件支持结束的那一天。

## 设备状态

| 设备 | 优先级 | 本机基线 | 当前结论 |
| --- | --- | --- | --- |
| [Sharp AQUOS R5G](devices/aquos-r5g/README.md) | P0 | docomo SH-51A；Android 12；S3290 / 03.00.06；4.19.125-perf | ADB 已连接；BL 锁定；Root 未在本机验证 |
| [Huawei P20 Pro](devices/huawei-p20-pro/README.md) | P1 | 具体型号、区域、固件待采集 | Root 与恢复条件待确认 |

R5G 的骁龙 865、12 GB 内存、256 GB 存储与 1440 × 3168 Pro IGZO 屏幕是优先研究的原因。改造后须保留显示、刷新率、色彩、通信等关键功能，而非只追求 Root。

## AQUOS R5G 研究资料

[研究资料集](devices/aquos-r5g/research/README.md)以 docomo SH-51A 为主，按来源区分原厂设计、官方手册、开发者访谈、社区观察和本机数据。

[硬件与设计](devices/aquos-r5g/research/hardware.md) · [源码索引](devices/aquos-r5g/research/source-map.md) · [手册页码与问答](devices/aquos-r5g/research/manual.md) · [社区研究](devices/aquos-r5g/research/community.md) · [更新年表](devices/aquos-r5g/research/updates.md) · [固件台账](devices/aquos-r5g/research/search.md) · [检索记录](devices/aquos-r5g/research/queries.md) · [本机样本](devices/aquos-r5g/research/observations.md)

## SH-51A 实测归档

[实测报告、工具与校验清单](lab/README.md)收录了系统更新查询、A/B 分区、fastbootd、Recovery 和 9008 实验。当前已验证 B 槽正常启动，未验证独立切回 B 的方法。

[03.00.02 开源代码归档](https://github.com/Fuck-GH-Admin/Android-Root-Lab/releases/tag/sh51a-03.00.02-source)仅供源码研究。**尚无可核验的 03.00.06 完整线刷包。**

## 研究资料导航

| 文件 | 内容 |
| --- | --- |
| [R5G 运营商版本与备份风险](reports/2026-12-14-sh51a-backup-risk.md) | 四个版本的更新记录、临时权限风险及恢复条件 |
| [SH-51A 本机基线](devices/aquos-r5g/baselines/2026-12-12-adb.md) | 原始 README 原样归档 |
| [SH-51A 官方资料](devices/aquos-r5g/references/official.md) | 规格、支持状态、系统更新与说明书入口 |
| [SH-51A 源码目录](devices/aquos-r5g/references/source-releases.md) | 13 个 GPL/LGPL 发布版本、版本差异与来源 |
| [P20 Pro 官方及社区资料](devices/huawei-p20-pro/references/official-and-community.md) | 厂商规格、HiSuite、LineageOS 历史支持 |
| [Android 平台架构](references/android/architecture.md) | AVB、A/B、动态分区、Treble、SELinux、显示体系 |
| [来源索引](references/README.md) | 资料入口、来源分类、核查日期 |
| [研究路线](docs/ROADMAP.md) | 阶段目标与验收条件 |
| [首轮资料调查](reports/2026-12-12-foundation.md) | 已确认的发现、证据差距与后续任务 |

## 目录结构

```text
devices/
  aquos-r5g/
    baselines/
    research/
    references/
  huawei-p20-pro/
    references/
references/
  android/
docs/
lab/
reports/
```

## 证据与安全

本机观测、官方资料、社区声明分别归档；每份报告须标注适用型号和版本。未验证不等于不可行，也不等于成功。仅研究自有、获授权设备；固件写入、数据擦除等操作须另行获得设备所有者批准，并先确认恢复条件。公开仓库不存储 IMEI、序列号、账号、密钥、用户数据或未授权的固件副本。

当前已完成启动模式实测和恢复条件核对，未解锁、切槽或刷写。
