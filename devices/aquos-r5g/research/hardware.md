# SH-51A 的原厂设计

[返回资料目录](README.md) · [按功能查手册](manual.md) · [显示源码路径](source-map.md) · [对照独立测试](community.md)

资料核对至 2026-12-14。硬件参数采用 docomo 版 SH-51A 的规格。两篇夏普工程师访谈谈到整个 R5G 系列，下文把系列设计和本台样机的观测分开。

## 为什么屏幕同时出现 1、60 和 120 Hz

2020 年 3 月，夏普为 SH-51A 公布了约 6.5 英寸、1440 × 3168、120 Hz 的 Pro IGZO 液晶屏，标称约 10 亿色、最高亮度 1,000 cd/m²。[发布资料](https://corporate.jp.sharp/news/200318-c.html)给出面板指标，[显示技术页](https://jp.sharp/products/sh51a/display.html)介绍背光和色彩控制。本机尚无亮度计或色度计的读数。

| 观察位置 | 资料中的数字或现象 | 复核时要区分什么 |
| --- | --- | --- |
| 面板驱动 | [夏普研发访谈下篇](https://blog.jp.sharp/2020/07/08/23872/)介绍内容自适应的 1–120 Hz 控制。[开发者专访](https://k-tai.watch.impress.co.jp/docs/interview/1246992.html)举例说明触摸时提速、静止时降低刷新频率 | 访谈解释省电设计，没有逐档列出每个可用频率 |
| Android 显示模式 | [本机基线](../baselines/2026-12-12-adb.md)枚举到 60 Hz、120 Hz，分辨率 1440 × 3168 | 这两项是系统对外报告的模式。判断静态画面下的面板实际驱动还要独立测量 |
| 应用画面 | [Android 12 手册 PDF 第 181 页](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=181)说明高速显示效果受应用、剩余电量和温度影响 | 应用每秒提交的画面数量、重复显示的帧和面板刷新次数要分别记录 |
| 触控输入 | [性能页](https://jp.sharp/products/sh51a/performance.html)介绍高速触控面板和控制系统。[社区设置资源](community.md)把触控采样和高速显示分成两个项目 | 触控事件频率要独立观察，屏幕规格不足以确定端到端触控延迟 |

### 同一幅图为什么可能显示不同

- **环境光**　夏普称 RGB 传感器会识别环境色温，智能色彩匹配再调整显示。比较白点时应记录照明和自动调节状态。
- **画面内容**　Rich Color Technology Mobile 通过背光和明暗层次控制改善观感。不同明暗面积的画面可能触发不同处理。复测亮度需要保留画面、显示时长和亮度设置。
- **输入格式**　[规格表](https://jp.sharp/products/sh51a/spec.html)列出 HDR10、Dolby Vision、HLG、VP9 和 YouTube HDR 等支持项。手册另有面向普通视频的虚拟 HDR。比较时应注明内容格式、播放器、画质模式和增强开关。厂商的色彩数量说明没有单独说明各环节的原生位深。
- **系统组件**　本机文件清单里有高速显示设置和显示扩展服务。[文件记录](observations.md)可用于定位版本。两个应用的存在还不足以解释面板驱动的全部行为。

## 从拍摄到回放

[夏普相机页](https://jp.sharp/products/sh51a/camera.html)与[规格表](https://jp.sharp/products/sh51a/spec.html)按用途区分镜头。这里保留厂商使用的“标准”和“超广角”称呼，避免把最高像素数和默认拍摄镜头混在一起。

| 部件 | 原厂说明 | 可对照的拍摄现象 |
| --- | --- | --- |
| 后置标准 | 约 1,220 万像素，F1.7，光学防抖 | 日常取景、弱光、移动主体 |
| 后置超广角 | 约 4,800 万像素，F2.9，电子防抖，承担 8K 广角录像 | 相同机位下比较视角，记录保存介质、光照和输出文件属性 |
| 后置长焦 | 约 1,220 万像素，F2.7，光学防抖，2 倍光学变焦 | 比较光学切换与继续放大后的画面 |
| 后置 ToF | 距离测量组件 | 区分景深信息和普通彩色画面 |
| 前置 | 约 1,640 万像素，F2.0 | 自拍与人脸识别分别记录 |

[开发团队访谈上篇](https://blog.jp.sharp/2020/06/22/23399/)介绍了从广角拍摄到视频再构图的设计。原机可以先拍摄广阔场景，再用“聚焦回放”跟随人物或宠物。这样得到的跟踪画面发生在回放阶段。另一个功能 AI Live Story Pro 会生成短片，夏普明确列出 8K、4K 60 fps、全高清 60 fps 的适用限制。比较原片、回放和自动剪辑时应分别保留记录。

## 性能、发热和供电

| 项目 | 设计资料 | 解释范围 |
| --- | --- | --- |
| 运算与存储 | Snapdragon 865 5G、12 GB LPDDR5、256 GB UFS 3.0，支持 Write Booster 和最高 1 TB microSDXC。[原厂规格](https://jp.sharp/products/sh51a/spec.html) | [本机](../baselines/2026-12-12-adb.md)报告 Adreno 650、约 11.38 GiB 的内存总量和约 220.24 GiB 的数据卷。容量单位、系统预留和分区范围都影响读数 |
| 热传导 | 开发者描述了 SoC 布局、铜质屏蔽罩和铜块向金属板传热的安排。[结构访谈和照片](https://k-tai.watch.impress.co.jp/docs/interview/1246992.html) | 芯片内部温度、表面温度与持续负载成绩各有测量方法。[独立跑分记录](community.md)测了其中两项 |
| 供电 | 内置电池 3,730 mAh，支持 USB PD 3.0。夏普用两颗充电 IC 分散热源。[并行充电说明](https://jp.sharp/products/sh51a/performance.html) | “并行充电”描述充电电路，是否在特定工作模式下绕过电池供电仍需另外的电路或电流记录 |
| 持续负载 | 厂商的性能提升百分比以 AQUOS R2 SH-03K 为对照 | 复测本机要标明系统版本、环境温度、充电状态、负载时长和冷却间隔 |

## 机身、接口和通信

- [外观设计](https://jp.sharp/products/sh51a/design.html)给出 Black Ray 和 Aurora White 两种配色、表面加工和内凹轮廓铝框。机身约 162 × 75 × 8.9 mm，重约 189 g。前置相机和正面指纹区占用屏幕上下边沿，游戏与全屏视频可对照[实机照片](https://usedoor.jp/howto/digital/android-smartphone/aquos-r5g-review-in-docomo-sh51a/)。
- [docomo 详细规格](https://www.docomo.ne.jp/support/product/sh51a/spec.html)将日本国内 5G 的 n78、n79 标为支持，n257 标为不支持。日本国内频段表与海外漫游表分列。具体地区入网、语音和运营商配置需按网络环境核对。[首批 5G 机型公告](https://www.docomo.ne.jp/info/news_release/2020/03/18_01.html)提供当年的发布背景。
- 同一规格页列出 USB 3.1 SuperSpeed、DisplayPort 1.4 和 HDCP。USB 文件传输、向外设供电、视频输出、把 8K 文件交给电视播放是四种不同场景。夏普的[电视回放示例](https://jp.sharp/products/sh51a/camera.html)使用存储介质或云端传递文件，示例本身没有测量 USB-C 直连输出的分辨率。
- [原厂功能表](https://jp.sharp/products/sh51a/spec.html)还列出 Wi-Fi 6、蓝牙 5.1、NFC/FeliCa、电视接收、指纹与人脸识别、Dolby Atmos 和高解析音频。[易用性说明](https://jp.sharp/products/sh51a/usability.html)介绍认证与防护。防水等级 IPX5/IPX8、防尘等级 IP6X 对应厂商规定的试验条件，旧机密封状态未测。
- 机型还有[夏普 SAR 说明](https://k-tai.sharp.co.jp/support/sar/d/sh51a/index.html)和[合规声明入口](https://k-tai.sharp.co.jp/support/d/sh51a/index.html)。阅读合规资料时保留型号、适用地区与文档版本。
