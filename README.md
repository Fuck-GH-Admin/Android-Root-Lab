# Android Root Lab

面向自有 Android 设备的系统研究与改造项目。目标是获得可维护、可恢复、可验证的实验环境，以夏普 AQUOS R5G 为主力、华为 P20 Pro 为备选；兼顾权限管理、系统定制、隐私研究和原厂硬件功能。

## 设备状态

| 设备 | 优先级 | 本机基线 | 当前结论 |
| --- | --- | --- | --- |
| [Sharp AQUOS R5G](devices/aquos-r5g/README.md) | P0 | docomo SH-51A；Android 12；S3290 / 03.00.06；4.19.125-perf | ADB 已连接；BL 锁定；Root 未在本机验证 |
| [Huawei P20 Pro](devices/huawei-p20-pro/README.md) | P1 | 具体型号、区域、固件待采集 | Root 与恢复条件待确认 |

R5G 的骁龙 865、12 GB 内存、256 GB 存储与 1440 × 3168 Pro IGZO 屏幕是优先研究的原因。改造后须保留显示、刷新率、色彩、通信等关键功能，而非只追求 Root。

## 研究资料导航

| 文件 | 内容 |
| --- | --- |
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
    references/
  huawei-p20-pro/
    references/
references/
  android/
docs/
reports/
```

## 证据与安全

本机观测、官方资料、社区声明分别归档；每份报告须标注适用型号和版本。未验证不等于不可行，也不等于成功。仅研究自有、获授权设备；固件写入、数据擦除等操作须另行获得设备所有者批准，并先确认恢复条件。公开仓库不存储 IMEI、序列号、账号、密钥、用户数据或未授权的固件副本。

当前阶段为基础资料收集和只读基线整理，未执行设备改造。
