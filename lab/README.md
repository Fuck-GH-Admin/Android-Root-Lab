# AQUOS R5G 实机资料与工具

适用设备为 docomo SH-51A，Android 12，S3290 / 03.00.06。观测时间为 2026 年 12 月 12 至 13 日，北京时间。最近一次完整记录显示 B 槽已启动，BL 锁定，验证启动为绿色。未解锁、切槽、刷写或运行临时 root。

## 从证据查结论

| 问题 | 已验证的范围 | 记录 |
| --- | --- | --- |
| 03.00.06 能否重新下载 | 恢复网络连通后显示已是最新版本，无可用下载地址。模拟旧版查询缺少已核实的原构建时间 | [固件查找](Android-Root-Lab-firmware/SH-51A/03.00.06/README.md) · [OTA 连通性](Android-Root-Lab-firmware/SH-51A/03.00.06/ota-network-20261212-213214/README.md) |
| 能否进入启动维护模式 | fastbootd 可查分区，未观察到持续可用的传统 Fastboot 或 Recovery | [模式与分区表](Android-Root-Lab-firmware/SH-51A/03.00.06/boot-modes-2026-12-12.md) |
| A 槽是什么版本 | 两槽有历史成功标记，只有 B 槽得到本次启动验证。布局差异不足以识别 A 的版本 | [5 份运行快照](runs/) |
| 9008 能否恢复 B 槽 | 从运行中的 Android 可进入并查询芯片。软件复位未成功，用户通过电源键退出。关机按键未观察到 9008，尚未验证选槽或恢复存储 | [QDL 实测](Android-Root-Lab-firmware/SH-51A/03.00.06/edl-qdl-20261212/README.md) · [独立恢复调查](Android-Root-Lab-firmware/SH-51A/03.00.06/recovery-review-20261213/README.md) |

## 资料范围

- [03.00.02 源码说明](Android-Root-Lab-firmware/SH-51A/03.00.02/README.md)和 [Release 原包](https://github.com/Fuck-GH-Admin/Android-Root-Lab/releases/tag/sh51a-03.00.02-source)保留 Sharp 开源发布内容。压缩包不能刷入手机。下载后使用对应目录的 SHA256SUMS 校验。
- [Linux USB 检查源码、构建脚本和规则](Android-Root-Lab-firmware/SH-51A/drivers/linux/README.md)随仓库发布。Windows ADB 驱动按 [Sharp 许可及下载页](https://k-tai.sharp.co.jp/support/developers/driver/index_en.html)获取。QDL 固定为[上游提交 eff21f2](https://github.com/qualcomm/qdl/tree/eff21f22b6e30a65acf37913b4648eb349961d1c)。
- [外部文件清单](EXTERNAL.sha256)记录源码、手册、驱动、OTA 证书包及当时构建的二进制校验值。手册链接见各报告。构建产物依赖本机环境，重编结果可能不同。公开校验只检查本仓库文件。
- 用户工作区内的未筛选日志、原始检查点、临时文件、个人标识和已安装工具不在公开包中。网络记录改为分组汇总。原始快照仅包含系统状态和分区表，不能用于刷写。
- [进度摘要](PROGRESS.md)保留采集时点的状态。新采集的本地快照和日志默认不纳入 Git。

## 离线复核

在本目录运行下列命令，需要 Linux、Python 3.12 或更高版本及 GNU coreutils。离线测试使用随附样本，无需连接手机。

```bash
./scripts/lab verify
./scripts/lab resume
./scripts/test-progress.py
```

连接已授权的 SH-51A 后，`./scripts/lab status` 读取启动状态，`./scripts/lab snapshot` 采集新的两份分区表并与基线比较。`./scripts/lab watch 90` 仅监测 90 秒 USB 枚举变化。上述脚本不触发手机重启或切槽。

`./scripts/checkpoint` 在本地保存进度、脚本、日志、快照与 03.00.06 资料。断电中断时可用 `./scripts/lab resume` 查找未完成目录。随附的 [USB 接收程序源文件](scripts/edl/receive.c)限定历史测试端口，运行会临时接管接口，不在日常检查中调用。
