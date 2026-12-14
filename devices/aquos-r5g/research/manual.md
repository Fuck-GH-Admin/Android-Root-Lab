# SH-51A 手册与官方问答速查

[返回资料目录](README.md) · [设计背景](hardware.md) · [更新记录](updates.md)

## 如何查原文

主本为 docomo 的 [SH-51A 日文详版手册，Android 12](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf)。下表链接指向 PDF 文件页，括号内为纸面印刷页码。比如输入 PDF 第 181 页，页脚显示 162。部分浏览器忽略页码锚点时，可下载后按页跳转，或搜索表中的日文词。

[手册入口](https://www.docomo.ne.jp/support/manual/sh51a/index.html)用于切换版本。[Android 10 英文详版](https://www.docomo.ne.jp/english/binary/pdf/support/trouble/manual/download/SH-51A_E_syousai_10.pdf)便于对照发布初期的操作。官方 FAQ 有些沿用早期设置名称，菜单位置应按系统版本复核。

| 想查的功能 | PDF 页（印刷页） | 日文检索词与内容 |
| --- | --- | --- |
| 机身防护 | [43–49](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=43)（24–30） | `防水`、`防塵`，使用条件、接口和保养注意事项 |
| 电源操作 | [53](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=53)（34） | `強制`，常规电源操作与强制关机。另见[上轮手册检索范围](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/recovery-review-20261213/README.md) |
| 照片与摄像 | [132–139](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=132)（113–120） | `8Kワイド`，照片尺寸和广角录像模式分别介绍。第 138 页说明光照及存储卡写入条件 |
| 回放后重新取景 | [144](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=144)（125） | `フォーカス再生`，识别主体、主子画面和保存结果。留意原片是否只存于云端 |
| 系统节能 | [179](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=179)（160） | `長エネスイッチ`，与亮度和高速显示设置一起核对 |
| 显示 | [180–181](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=180)（161–162） | `なめらかハイスピード表示`、`バーチャルHDR`、`リラックスビュー`，按应用调节、画质增强和使用限制 |
| 音效 | [184–185](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=184)（165–166） | `Dolby Atmos`，可与耳机、扬声器和应用自身音效对照 |
| AQUOS 功能 | [186–188](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=186)（167–169） | `リッチカラーテクノロジーモバイル`、`ゲーミング設定`，包括颜色、滚动、游戏显示和通知 |
| 解锁屏幕 | [194–197](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=194)（175–178） | `顔認証`、`指紋`，用于用户身份验证。引导加载程序的锁定状态另见[本机记录](observations.md) |
| 诊断 | [211](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=211)（192）和 [234](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=234)（215） | `セルフチェック`、`セーフモード`，按症状检查及在安全模式下排查应用影响 |
| 电脑与外设 | [219–221](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=219)（200–202） | `USBの設定`、`USB3.1で接続する`、`キャスト`。第 220 页提到传输速度和特定环境下的稳定性，第 221 页另述投屏 |
| 发热和运行异常 | [232–234](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=232)（213–215） | `熱くな`、`電池`，对照故障排查章节和[连续负载实测](community.md) |
| 系统更新 | [241–243](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=241)（222–224） | `ソフトウェアアップデート`，更新的种类、下载、安装、重启和注意事项 |
| 技术参数 | [248–249](https://www.docomo.ne.jp/binary/pdf/support/manual/SH-51A_J_syousai_12.pdf#page=248)（229–230） | `主な仕様`，可与[运营商详细规格](https://www.docomo.ne.jp/support/product/sh51a/spec.html)核对 |

## 按现象查夏普问答

以下条目均来自[夏普 SH-51A 专区](https://sharpmobile.zendesk.com/hc/ja/categories/360002814591-AQUOS-R5G-SH-51A)。厂商列举的是可能影响现象的条件，具体样机还需保留当时的设置和版本。

| 现象 | 官方提示 | 复核时值得记录 |
| --- | --- | --- |
| [8K 录像偶尔无法写入 microSD](https://sharpmobile.zendesk.com/hc/ja/articles/360040943992) | 厂商推荐 UHS 速度等级 3（U3）。写入速度不足会影响保存 | 卡的速度等级与容量分开记，另记保存到内置存储时的表现 |
| [锁屏提示正在慢速充电](https://sharpmobile.zendesk.com/hc/ja/articles/360040944612) | 剩余电量较多、机温较高或某些适配器都会影响提示 | 电量、温度、适配器和连接条件 |
| [游戏分辨率变化](https://sharpmobile.zendesk.com/hc/ja/articles/360040944352) | 游戏设置可在画质和流畅优先之间选择。改变设置会结束正在运行的游戏 | 同时记录游戏内分辨率、系统偏好和屏幕模式 |
| [游戏画面异常](https://sharpmobile.zendesk.com/hc/ja/articles/360041372871) | 官方排查项包括游戏登记、性能偏好和缺口区域显示 | 画面截断、分辨率变化和卡顿分别描述 |
| [来电时没有画面](https://sharpmobile.zendesk.com/hc/ja/articles/360041372671) | 免打扰或游戏通知限制会影响来电界面 | 当时的前台应用、通知限制和通话记录 |
| [无铃声或无法调节铃声音量](https://sharpmobile.zendesk.com/hc/ja/articles/360040944252) | 核对声音例外和游戏中的屏蔽选项 | 把来电界面、声音、振动分项记录 |

## 更新、诊断与下载入口

- [docomo 更新简明指南](https://www.docomo.ne.jp/binary/pdf/support/product_update/sh51a/sh51a_software_device.pdf)和[本机菜单核对](../../../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/ota-network-20261212-213214/README.md)都涉及系统更新。第 243 页所述无法返回旧版针对用户执行常规系统更新的情形。维修流程及其版本策略需要另找适用资料。
- [夏普预装内容重新下载页](https://k-tai.sharp.co.jp/support/d/sh51a/prein/index.html)列出 Dolby Vision / Dolby Atmos 演示视频，并标注机型限制。查整机软件时可按下载对象区分演示内容、驱动、开源归档和系统升级。
- [机型支持首页](https://k-tai.sharp.co.jp/support/d/sh51a/index.html)提供问答、聊天、系统升级、合规文件和运营商咨询入口。电话渠道的地区与语言说明见[检索台账](search.md)。

本次核对使用的 Android 12 PDF 的 SHA-256 为 `3796330c0dd8fec94afafee7f4adb8e626381611e99dcef2efa1d5446f593f41`。若官网替换文件，优先按章节名和日文关键词查找。目录只保留中文摘要和出处。
