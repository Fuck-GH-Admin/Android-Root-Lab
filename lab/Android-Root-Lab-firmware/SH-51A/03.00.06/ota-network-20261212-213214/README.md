# SH‑51A 系统 OTA 连通性验证

2026 年 12 月 12 日，北京时间。设备为 docomo SH‑51A，系统为 Android 12 `03.00.06`，安全补丁为 2023 年 4 月 1 日。

1. 手机直接访问 `android.clients.google.com` 和 `android.googleapis.com` 的 HTTPS 测试均超时。常规连通性检查和 docomo 支持网站可以访问。系统更新应用显示「无法检查更新」，上次成功时间为 5 月 5 日。
2. 通过 USB ADB 反向转发将 HTTPS 代理连接交给主机现有的网络代理。两个测试域名的 HTTPS 连接均成功建立。直接测试的是网站根路径，HTTP 404 表示服务器响应了该路径。
3. 重新触发手机的系统更新检查。应用显示「系统已是最新版本」，上次成功检查时间刷新为当天 21:32。没有出现 OTA 下载入口，也没有发现本次检查生成的可读取系统 OTA 文件。
4. 恢复了手机原来的代理设置，移除了此次添加的 ADB 反向转发。手机仍运行 `03.00.06`。

[更新页文字记录](updater.txt)记载了界面上的结果。[CONNECT 汇总](connect-summary.csv)按两项测试域名和其余连接分组。HTTP_200 仅表示代理建立隧道，no_status 表示该行未记录状态，不能把两类行数相加作为独立请求数。原始日志留在本地。TLS 保持端到端加密，后台下载流量的内容无法据此确定。

[docomo 机型支持页](https://www.docomo.ne.jp/support/product/sh51a/) · [版本记录](https://mobilegadget.jp/blog-entry-2792.html)

## 从 SH‑51A 的「设置」核对更新入口

在 Android 12、版本 `03.00.06` 上，按 [docomo 的 SH‑51A 更新手册第 2 页](https://www.docomo.ne.jp/binary/pdf/support/product_update/sh51a/sh51a_software.pdf#page=2) 从「设置 → 系统 → 系统更新」进入。系统任务记录的启动方是 `com.android.settings`，界面显示 Android 12 和 2023 年 4 月 1 日的补丁级别。

| 项目 | 实机结果 |
| --- | --- |
| 整机系统更新 | 实际启动 `com.google.android.gms/.update.SystemUpdateActivity`，动作是 `android.settings.SYSTEM_UPDATE_SETTINGS` |
| Google Play 系统更新 | `android.settings.MODULE_UPDATE_SETTINGS` 解析到 `com.android.vending/com.google.android.finsky.systemupdateactivity.SystemUpdateActivityAlias` |
| 夏普设置应用 | `Settings-sharp-release.apk` 的系统更新控制器包含 docomo 机型判断。实机主入口配置为 true，附加更新入口配置为 false |
| 运营商附加动作 | 设置应用点击时会检查运营商配置，本机 `ci_action_on_sys_update_bool` 为 false |

本次核对确认了系统更新界面由 Google Play 服务承载。仅凭界面包名和加密连接日志，无法确定谁提供固件文件。已检查的入口参数没有提供起始版本选项。上述手机联网结果属于 `03.00.06`。

## 旧版本匿名查询

2026 年 12 月 12 日，在主机上参考 [mouseos 的公开 OTA 查询实现](https://github.com/mouseos/ota-archive/blob/def11ced31a20e7d81a8139692ab17d6b4b40742/scripts/resolve.py) 做了三次独立查询。请求使用机型与构建信息，未使用手机序列号、账户或登录凭据。下表记录响应摘要。

| 起始构建 | 服务域名 | HTTP | statsOk | 更新地址 |
| --- | --- | --- | --- | --- |
| 推定 03.00.02 | android.clients.google.com | 200 | true | 未返回 |
| 推定 03.00.02 | android.googleapis.com | 200 | true | 未返回 |
| 实机 03.00.06 的构建参数 | android.clients.google.com | 200 | true | 未返回 |

旧版本的候选指纹为 `DOCOMO/SH-51A/SH-51A:12/S3290/03.00.02:user/release-keys`。其中构建 ID `S3290` 沿用本机值，旧版构建时间因未知而填 0。对照使用本机 `03.00.06` 的指纹和构建时间 `1680019244`。三次响应均可解析。HTTP 成功只说明请求得到处理，旧版完整指纹及时间仍待核实，无法由此判断旧版真机能否收到更新。

同时查询了 [OTAChecker](https://otachecker.com/) 的 SHARP 和 DOCOMO 记录，以及 mouseos 归档中的 [Sharp](https://github.com/mouseos/ota-archive/tree/main/OTA/Google/sharp) 和 [docomo](https://github.com/mouseos/ota-archive/tree/main/OTA/Google/docomo) 目录，均未查到 SH‑51A 的包。
