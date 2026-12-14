# SH-51A 03.00.06 固件查找记录

截至 2026 年 12 月 12 日，尚未找到可下载且能核对为 docomo SH-51A、构建 `S3290 / 03.00.06` 的原厂完整线刷包或 OTA。该目录仅保存核验资料。

## 版本与来源

- 连接设备通过只读 ADB 查询确认型号为 `SH-51A`，构建为 `S3290 / 03.00.06`，系统为 Android 12，补丁级别为 `2023-04-01`。
- Sharp 公告记录了 2023 年 4 月 20 日的更新。同期报道将目标构建列为 `03.00.06`，并列出此前的 `03.00.01`、`03.00.02`、`03.00.04` 和 `03.00.05`。[Sharp 公告](https://k-tai.sharp.co.jp/support/d/sh51a/index.html) · [版本记录](https://mobilegadget.jp/blog-entry-2792.html)
- docomo 的机型页显示更新分发已经结束，旧的单机型更新页面已跳转至通用更新列表。历史索引记录了一个 2023 年 6 月 4 日的页面快照，此次未能读取快照内容。[docomo 支持页](https://www.docomo.ne.jp/support/product/sh51a/index.html) · [历史快照](https://web.archive.org/web/20230604174709/https://www.docomo.ne.jp/support/product_update/sh51a/index.html)
- Sharp 的公开源码目录中最高列出 `03.00.02`，该目录发布 GPL/LGPL 源码。公开论坛、固件镜像和代码托管目录的搜索没有找到能核对机型及版本的可下载包。[Sharp 开源软件目录](https://k-tai.sharp.co.jp/support/developers/oss/sh51a/index.html)

## 归档与来源

| 文件 | 内容 |
| --- | --- |
| [启动模式与 A/B 槽位实测](boot-modes-2026-12-12.md) | 记录 Recovery、传统 Fastboot、fastbootd 和 9008 的实测结果、分区大小及退出后的启动状态。 |
| [9008 维护与关机按键测试](edl-qdl-20261212/README.md) | 第三轮实测记录及 USB 日志 |
| docomo-update-guide.pdf（本地） | docomo 发布的 SH-51A 系统更新说明，已检查 PDF 可读且首页标有 SH-51A。[官方下载地址](https://www.docomo.ne.jp/binary/pdf/support/product_update/sh51a/sh51a_software_device.pdf) |
| ota-trust-certs.zip（本地） | 从连接设备读取的系统 OTA 公钥证书归档，SHA‑256 与设备上的原文件一致，可作将来核对 OTA 签名的参考。[AOSP 签名文档](https://source.android.com/docs/core/ota/sign_builds) |
| [外部文件校验值](../../../EXTERNAL.sha256) | 上述两个本地文件的 SHA‑256。 |

证书指纹（SHA‑256）为 `B3:AB:AB:7C:48:E5:6B:81:07:B8:BE:C4:5C:51:21:B9:D2:F9:E1:A9:9F:60:3F:0F:69:7E:21:EE:DE:BE:02:C2`。
