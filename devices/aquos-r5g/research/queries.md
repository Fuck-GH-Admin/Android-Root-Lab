# R5G 检索词与渠道记录

[返回资料目录](README.md) · [候选文件和下载对象](search.md) · [社区项目对照](community.md)

## 记录范围

本页按 2026-12-12 至 12-14 保留下来的查询、项目文件、站点响应与实验笔记复原。保留能影响复查的词组、目标站点、时间与返回类型。早期笔记只有来源和结果的地方沿用原始链接。没有保存每一次搜索的完整排名、所有跳转页或搜索引擎缓存。下列词组按主题合并，未把改写后的检索词冒充逐字日志。

| 日期 | 主要检索和实际核对 | 记录位置 |
| --- | --- | --- |
| 12-12 | 机型、平台、初始系统、官方规格、支持状态、GPL 目录、升级公告、OTA 索引 | [首轮资料调查](../../../reports/2026-12-12-foundation.md)、[系统更新调查](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/README.md) |
| 12-12 至 12-13 | 设备手册、A/B 分区、启动界面、USB 识别、QDL 文档、恢复入口 | [实测索引](../../../lab/README.md)、[独立恢复核对](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/recovery-review-20261213/README.md) |
| 12-14 | 运营商版本对照、历史公告、同代预编译文件、公开镜像目录、共享存储和备份范围 | [版本记录](updates.md)、[文件台账](search.md)、[本机观察](observations.md) |
| 12-14 | 03.00.02 归档复核、多语种整包检索、社区项目与发布附件、中文咨询渠道 | 下列检索词与渠道表 |
| 12-14 归档补查 | 原厂设计说明、研发访谈、使用手册、论坛和媒体实测、设备配置文件 | [设计](hardware.md)、[源码](source-map.md)、[手册](manual.md)、[社区](community.md) |

## 关键词和检索范围

| 用途 | 查询样例或组合 |
| --- | --- |
| 精确识别 | `"SH-51A"`、`"SH51A"`、`"AQUOS R5G"`、`"Banagher" sharp`、`DOCOMO/SH-51A/SH-51A`、`S3290` |
| 两个目标版本 | `"SH-51A" "03.00.02"`、`"SH-51A" "03.00.06"`、`030002`、`SH-51A_S3290`。分别搭配 `OTA`、`payload.bin`、`update`、`zip`、`stock ROM`、`factory image` |
| 中文下载线索 | `夏普 SH51A SH-51A R5G 日版 固件下载 线刷包 原厂 ROM 卡刷包 docomo`，另查 `夏普R5G`、`原厂包`、`救砖包` |
| 英文和俄文线索 | `"SH-51A" "firmware" AQUOS R5G download flash file`、`"Banagher" SH-51A firmware rom zip`、`Sharp Aquos R5G SH-51A прошивка скачать стоковая 4pda` |
| 日文公告与历史 | `SH-51A ソフトウェアアップデート`、`ビルド番号`、`ファームウェア ダウンロード`、`Android 12 手動`、`前のバージョンに戻す` |
| 设计资料 | `AQUOS R5G Pro IGZO 120Hz 10億色`、`開発者インタビュー`、`放熱 純銅`、`5G アンテナ`、`8K フォーカス再生` |
| 实测与使用反馈 | `SH-51A 実機レビュー 発熱 連続利用`、`なめらかハイスピード表示`、`アップデート 通知`、`夏普 AQUOS R5G 實測 續航 開箱` |
| 运营商和售后 | `SHG01`、`SH-RM14`、`908SH` 分别查各运营商公告。另用 `docomo 中国語 海外から お問い合わせ`、`夏普中国 手机 客服热线` 查语言和地区 |

组合检索用过中、日、英、俄文及多种网页搜索入口。`SH` 经常匹配 Shell 教程，`R5G` 也会匹配配件和其他地区的销售资料。命中后用机型、运营商、文件标签和具体页面内容再次筛选。

## 按渠道保留本次返回

| 来源和查法 | 观察记录 | 覆盖范围 |
| --- | --- | --- |
| [GitHub 仓库搜索](https://github.com/) | `"Banagher" sharp` 命中三条设备树或预编译项目记录。`"AQUOS R5G"` 还返回内核、研究截图、不同运营商的项目和无关配件内容 | [社区项目表](community.md)按同一提交合并重复结果，分开记录目录内容和发布页 |
| GitHub 代码搜索 | `"SH-51A"` 分别搭配 `"03.00.02"`、`"03.00.06"`、`"payload.bin"`，当次均返回零条。与 `"OTA"` 组合返回的前 30 条含统计文件和无关文档 | 搜索索引和默认分支有范围限制。单独核对下表列出的仓库树和发布记录 |
| [GitLab](https://gitlab.com/) | 项目列表接口曾对 SH-51A、Banagher 返回 429。后来另一次按 `SH-51A`、`Banagher`、`AQUOS R5G` 的项目名查询正常返回，各为空 | 分别保留限流与正常空结果。项目名搜索没有遍历每个项目的文件、发布附件或私有内容 |
| [Internet Archive](https://archive.org/) | 软件和数据集合关键词组合返回一个无关的手机壳模型。按标题和标识符再次筛选返回零条 | 归档条目搜索与 Wayback 网页快照不同，后者确实取到了运营商旧公告 |
| [Hugging Face](https://huggingface.co/datasets) | 数据集名称查询 `SH-51A` 和 `Banagher` 均为空 | 仅数据集索引 |
| [SourceForge](https://sourceforge.net/) | 宽泛搜索返回大量无关项目，精确查询 `"AQUOS R5G"` 和 `"Banagher"` 的目录请求返回 404 | 记录查询页状态，未核对所有项目的文件历史 |
| [Android File Host](https://androidfilehost.com/) | 分别用 `SH-51A`、`Banagher` 和 `AQUOS R5G` 查询，出现读取超时 | 内容待核实 |
| [Needrom](https://www.needrom.com/) | 型号搜索和 Sharp 分类页直连遇到 TLS 错误 | 内容待核实 |
| 固件与论坛站点限定检索 | 搜索范围含 Android File Host、SourceForge、FirmwareFile、Needrom、firmware.center、HalabTech、4PDA、FirmwarePanda | 返回的部分 HalabTech 结果为设备规格比较，未见可核验目标包。仅检查了公开索引结果 |
| 中文站点限定检索 | 组合查过贴吧、酷安、哔哩哔哩、百度网盘公开页、ROM 下载站和论坛，域名含 `romjd.com`、`romleyuan.com`、`52pojie.cn` | 本轮组合未返回可核验整包。站内登录可见内容及未被索引文件未统计 |
| OTA 专项与本地范围 | OTAChecker、mouseos、Android Dumps、手机共享存储、项目下载目录和可访问云盘的目标名称 | [OTA 查询细节](search.md)和[本机记录](observations.md)。云盘仅做目标文件名匹配，未公开私人目录或文件清单 |

## 公开项目和附件

以下仓库在 12 月 14 日的 Releases 列表请求中各返回 0 条。数量仅描述 GitHub Releases。当时还能看到以下 Git 文件或项目说明。

| 仓库 | 目录或项目记录 |
| --- | --- |
| [Ruyue-Kinsenka 设备树](https://github.com/Ruyue-Kinsenka/android_device_sharp_Banagher/tree/36d307376193c707eb0835869a3828cea0848b6b) | 递归树 73 项，包含 Android 产品文件、板级配置、设置模块 |
| [RUYUE-AOSP-STUDIO 设备树](https://github.com/RUYUE-AOSP-STUDIO/android_device_sharp_Banagher/tree/36d307376193c707eb0835869a3828cea0848b6b) | 同一提交、同样 73 项 |
| [预编译项目](https://github.com/Ruyue-Kinsenka/android_device_sharp_Banagher-prebuilt/tree/3012021d02c1ddbe5ae2566938e77ac048af9722) | 递归树 67 项，单项文件的版本证据见[台账](search.md) |
| [内核项目](https://github.com/Ruyue-Kinsenka/android_kernel_sharp_msm4.19/tree/e025af70e9b13ef352699fd0494e2fae59b4ef6f) | 核对项目描述、分支与提交，未逐文件检查整棵内核树 |
| `gwu7/sharp-aquos-r5g-research` | 记录到提交 `4ad699d4`，递归树 4 项，含两张截图、目录和忽略规则。没有随附完整系统包 |

树的项数包含目录。部分仓库的 README 请求曾超时、传输失败或返回 404，已另查公开目录和发布列表。另一个独立对象是[本项目 Release](https://github.com/Fuck-GH-Admin/Android-Root-Lab/releases)，查得 03.00.02 源码和校验清单。早先核对本项目时，Actions 运行与构建产物计数均为 0。

## 链接复核

2026-12-14 复查本资料集的 80 个外部地址，按去除页码锚点后的 URL 去重。78 个最终返回 HTTP 200，包括会跳到通用页的 docomo 历史地址。SOGI 的开箱介绍可从网页检索结果读取，直接请求返回 403。Needrom 主页发生 TLS 错误。这个计数只描述链接检查，和上表中具体检索请求的成败分别记录。

## 如何补录后续线索

一条记录至少保留检索日期、公开出处、运营商和型号、原始文件名、构建号及证据类型。拿到文件后再补充字节数、摘要、包内元数据、签名核验结果及覆盖的分区。若只有公告、搜索摘要、截图或不可访问的页面，原样标明证据范围。内容变化时新增日期，保留前次的返回情况。
