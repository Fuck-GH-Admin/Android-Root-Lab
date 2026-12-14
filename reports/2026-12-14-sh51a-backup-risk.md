# R5G 运营商版本与 SH-51A 备份风险

2026-12-14。评估对象为 docomo SH-51A，Android 12，S3290 / 03.00.06，系统与 Vendor 安全补丁均为 2023-04-01，内核 4.19.125-perf。数据来自[本机基线](../devices/aquos-r5g/baselines/2026-12-12-adb.md)。本次核对没有运行提权程序，没有写入或切换手机分区。

**结论**　其他运营商的成功记录不足以证明本机兼容。即使临时获得最高用户权限，也不能保证读出全部固件或在设备无法启动时将其恢复。对于这台设备，目前最重要的缺口是脱离 Android 后的恢复途径。

## 同一商品名下的不同发行版本

下表列出可核对的构建样本，日期列采用各自来源的时间含义。它们不代表可互刷的镜像，也不用于推断补丁先后顺序。

| 发行渠道 | 型号 | 构建样本 | 日期与来源 |
| --- | --- | --- | --- |
| NTT docomo | SH-51A | S3290 / 03.00.06 | 2023-04-01 为[本机安全补丁日期](../devices/aquos-r5g/baselines/2026-12-12-adb.md)，[Sharp 支持页](https://k-tai.sharp.co.jp/support/d/sh51a/index.html)另列更新公告 |
| au | SHG01 | 03.00.04 | 2022-11-24 的 [au 更新记录](https://www.au.com/support/service/mobile/manual/smartphone/sharp/)中 SHG01 条目 |
| Rakuten Mobile | [SH-RM14](https://corporate.jp.sharp/news/200618-a.html) | 03.00.04 | 2022-11-28 的[乐天更新记录](https://network.mobile.rakuten.co.jp/information/software/aquos-r5g/) |
| SoftBank | [908SH](https://k-tai.sharp.co.jp/business/aer_models.html) | S2011 | 2023-07-20 的 [SoftBank 公告](https://www.softbank.jp/mobile/info/personal/software/20230720-01/) |

au 和乐天使用过相同的版本字符串。它不能唯一标识一份系统镜像。运营商公告只证明各自发布过这些构建，不能证明内核配置、厂商修改、补丁和签名相同，也不能据此判定某个临时 root 程序安全或兼容。本次没有取得能验证 SH-51A 03.00.06 适用性的证据。

## 临时权限的风险

“临时”描述权限维持的时间。程序在运行期间产生的写入、数据损失或泄露可能在重启后继续产生影响。

| 情况 | 风险判断 |
| --- | --- |
| 只改变内存状态，运行失败 | 可能卡死、重启或丢失未保存数据。单次重启不能证明设备永久损坏 |
| 更改启动分区、验证数据或持久配置 | 可能导致验证失败、反复重启或无法启动。风险取决于实际写入及可用的恢复入口。[Android Verified Boot](https://source.android.com/docs/security/features/verifiedboot/verified-boot) |
| 在系统运行中复制分区 | 不同时间的副本可能不一致。文件校验值可以发现副本变化，无法证明整组能恢复 |
| 已有镜像但手机无法进系统 | 仍需独立入口、设备接受的恢复工具和匹配的镜像。防回滚还可能阻止旧版本启动。[AOSP 启动流程](https://source.android.com/docs/security/features/verifiedboot/boot-flow) |

没有足够数据估算该型号的变砖概率。未知程序自称临时或只读，不能证明它不会更改持久状态。

## 什么才算有恢复保障

1. **访问范围。** Android 的 [SELinux](https://source.android.com/docs/security/features/selinux) 也约束 root 进程。取得 UID 0 与取得所有设备节点的读取权限是两个独立条件。
2. **副本范围。** 现有 5 次快照记录启动属性和 super 布局，不含分区内容。[硬件支持的密钥](https://source.android.com/docs/security/features/keystore)可能由安全环境掌管。裸存储副本不能替代可验证的个人文件和应用数据备份。
3. **可恢复性。** 要能在 Android 不启动时到达恢复环境，并有可用、匹配且获设备接受的恢复流程。当前[9008 实测](../lab/Android-Root-Lab-firmware/SH-51A/03.00.06/edl-qdl-20261212/README.md)只证实从正常系统进入后能查询芯片信息，软件复位没有可靠退出，关机按键尝试未出现 9008。没有验证写回、选槽或完整恢复。

在这种状态下，建议保留已验证可用的 B 槽，优先做好个人数据的独立备份并验证可读性。若以后获得同型号原厂恢复资料，先核对机型、构建、完整性和数据擦除范围。无需通过破坏现有系统来验证回退。
