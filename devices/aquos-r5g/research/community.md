# AQUOS R5G 的开发访谈、独立测试与社区项目

[返回资料目录](README.md) · [原厂设计](hardware.md) · [本机观测](observations.md) · [夏普源码对照](source-map.md)

下文按证据来源区分研发人员的解释、作者自行测量的数据、用户个案和公开项目文件。标为 R5G 系列的资料只作跨版本参考。检索日期为 2026-12-14。

## 研发人员解释了哪些取舍

| 原始资料 | 对象 | 值得追读的内容 |
| --- | --- | --- |
| [ケータイ Watch 开发者采访，2020-04-15](https://k-tai.watch.impress.co.jp/docs/interview/1246992.html) | R5G 系列 | 团队谈到在高速显示与静态功耗之间选择 IGZO，配图解释铜块、屏蔽罩及主板布局。还讨论了毫米波、成本与续航的取舍 |
| [夏普开发访谈上篇，2020-06-22](https://blog.jp.sharp/2020/06/22/23399/) | R5G 系列 | 从前代的广角录像、拍照和自动剪辑追溯到 8K 取景与回放，适合对照相机软件功能 |
| [夏普开发访谈下篇，2020-07-08](https://blog.jp.sharp/2020/07/08/23872/) | R5G 系列 | 说明静态内容下降低刷新频率和背光控制的思路，可与 Android 报出的显示模式并读 |

上述访谈能解释工程目标。评估一台经过多年使用、系统升级甚至维修的手机，还要看其具体面板、电池状态和软件版本。

## 第三方照片、样张和测量

| 来源 | 样机范围与条件 | 作者的记录 | 适合对照的本机信息 |
| --- | --- | --- | --- |
| [Mynavi 首发体验](https://news.mynavi.jp/article/20200319-999095/) | docomo SH-51A，2020-03-19，上市前展示 | 8K 广角取景、追踪回放、从视频提取静态照片的界面 | 分清录像、回放和截帧的实际输出 |
| [usedoor 实机图文](https://usedoor.jp/howto/digital/android-smartphone/aquos-r5g-review-in-docomo-sh51a/) | docomo 版，页面标注 2020-07-08 更新 | 正反面、边框、接口、屏幕缺口、正面指纹与多镜头拍摄示例 | 比对外观、握持和全屏布局，记录系统版本差异 |
| [モバイルびより 连续负载测试](https://mvno.xsrv.jp/docomo/5g-sh-51a-heat/) | SH-51A，2020-05-06，室温 27 °C，家用红外测温计，连续运行 AnTuTu | 首轮后表面约 38.5 °C，此后约 40 °C。五轮间成绩从约 57 万降到约 40 万，静置 10 分钟后温度回落，成绩恢复 | 记录每轮用时、测量部位、测温仪和冷却间隔。表面读数不能代替芯片传感器读数 |
| [すまコジ 使用与续航测试](https://smakoji.info/archives/7454) | 页面覆盖多个日本版本。作者列出 50% 亮度、高速显示开启等条件 | 各项以满电开始，视频两小时后余 85%，连续五轮 AnTuTu 后余 81%，放置 20 小时后余 86% | 这些是不同任务的独立读数。文章未给出与本机相同的固件、电池健康度及网络条件 |
| [SOGI 手机王中文开箱](https://www.sogi.com.tw/articles/sharp_aquos_r5g/6255238) | 台湾上市版本 | 上下缺口设计、Pro IGZO、摄录体验和功能界面 | 本次通过网页索引读到开箱介绍，另一次直连返回 HTTP 403。可辅助辨认外观与功能。频段、配置和更新记录按发行地区分别查证 |

### 用户报告中的条件与后续

- **没有收到推送，但能手动更新。** [价格网 SH-51A 讨论，2020 年 7 月](https://bbs.kakaku.com/bbs/J0000032524/SortID%3D23547762/)中有用户报告未收到通知，随后从设置完成更新。这里应区分是否收到通知、手动检查结果和是否取得可保存的更新文件。
- **更新后键盘无法切换字符。** [2020 年 8 月的跟帖](https://bbs.kakaku.com/bbs/J0000032524/SortID%3D23575863/)中，发帖人后来说明输入法选择发生变化，重新选择日语 S-Shoin 后恢复。保留后续说明有助于避免把输入法差异直接归给触控硬件。
- **长期使用的续航和夜景。** [一位 SH-51A 用户在 2025-08-11 更新的评价](https://review.kakaku.com/review/J0000032524/ReviewCD%3D1710158/)提到续航不及其前一台手机、白天和夜间成像体验不同，夏天充电和看视频时也能感到温热。没有电池容量实测或统一光照条件，适合作为观察问题，不能用于估计故障率。

## 社区的 Banagher 项目

下表链接固定到检查时的提交，便于上游变化后再核对。`Banagher` 是[本机主板标识](../baselines/2026-12-12-adb.md)。项目使用相同名字时，仍要查看目标机型、构建号和实际附件。

| 项目或文件 | 本次读取到的内容 | 仍缺的上下文 |
| --- | --- | --- |
| [Ruyue-Kinsenka 设备树](https://github.com/Ruyue-Kinsenka/android_device_sharp_Banagher/blob/36d307376193c707eb0835869a3828cea0848b6b/lineage_Banagher.mk)与[另一组织下的同一提交](https://github.com/RUYUE-AOSP-STUDIO/android_device_sharp_Banagher/tree/36d307376193c707eb0835869a3828cea0848b6b) | 产品名 `lineage_Banagher`，使用 LineageOS 通用配置。该文件中继承本机 `device.mk` 的一行处于注释状态。两处 HEAD 相同，按一份代码计 | 原作者使用的完整构建环境、具体运营商样机和启动记录 |
| [板级配置](https://github.com/Ruyue-Kinsenka/android_device_sharp_Banagher/blob/36d307376193c707eb0835869a3828cea0848b6b/BoardConfig.mk) | ARM64、`banagher_defconfig`、内核来源路径、若干分区尺寸及预编译文件引用 | 哪些参数是开发时的占位或目标配置，哪些由量产机直接测得 |
| [设置模块中文资源](https://github.com/Ruyue-Kinsenka/android_device_sharp_Banagher/blob/36d307376193c707eb0835869a3828cea0848b6b/parts/res/values-zh-rCN/strings.xml)及[偏好项定义](https://github.com/Ruyue-Kinsenka/android_device_sharp_Banagher/blob/36d307376193c707eb0835869a3828cea0848b6b/parts/res/xml/sharp_settings.xml) | 分开列出高速显示、触控高采样率和手套模式 | 用户界面的文字和选项没有给出硬件最终运行状态 |
| [R5G 内核项目](https://github.com/Ruyue-Kinsenka/android_kernel_sharp_msm4.19/tree/e025af70e9b13ef352699fd0494e2fae59b4ef6f) | 项目描述为 4.19.125，检查到 `r` 分支 | 本机内核带有 `-perf` 后缀，同一版本号下仍可能有不同配置和厂商改动 |
| [Banagher 预编译文件](https://github.com/Ruyue-Kinsenka/android_device_sharp_Banagher-prebuilt/tree/3012021d02c1ddbe5ae2566938e77ac048af9722) | 根目录含 dtb、dtbo、内核和模块。归档检查读到 dtbo 内的 `S1013 / 02.00.00` 字符串 | 目标发行版及各个文件是否来自同一构建，见[文件核对](search.md) |

### 一个可以复核的差异

把[社区配置文件](https://github.com/Ruyue-Kinsenka/android_device_sharp_Banagher/blob/36d307376193c707eb0835869a3828cea0848b6b/BoardConfig.mk)和本机 [fastbootd 报告](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/boot-modes-2026-12-12.md)、[super 元数据](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/slot-edl-20261212/lpdump-1.txt)放到同一单位比较。表内均为字节，`super` 比较的是设备总大小，未使用动态分区组的容量上限。

| 项目 | 社区配置 | 本机记录 | 取数位置 |
| --- | ---: | ---: | --- |
| boot | 100,663,296 | 100,663,296 | fastbootd，B 槽 |
| recovery | 104,857,600 | 104,857,600 | fastbootd，B 槽 |
| dtbo | 25,165,824 | 25,165,824 | fastbootd，B 槽 |
| super | 9,126,805,504 | 16,173,236,224 | lpdump 的 Block device table，另有 fastbootd 的 `0x3C4000000` 可交叉核对 |

三个项目数值相符，`super` 数值有差异。当前手头没有该配置所对应样机的同类原始记录。要解释差异，可继续收集配置历史、构建目的、对应运营商和当时的分区表，再判断差异来自哪里。

## 同系列的其他研究线索

公开检索还出现过以 SoftBank 908SH 为对象的临时权限研究和仅以截图展示结果的项目。前者的机型与本机不同，后者在检索到的版本中缺少能将图片对应到特定构建的独立记录。这里保留样本范围和证据类型。现有的[运营商差异报告](../../../reports/2026-12-14-sh51a-backup-risk.md)记录了四个版本，便于今后补入同版样机的新资料。
