# SH-51A 恢复能力调查进度

2026-12-13 10:55（北京时间）重新连接。Android 12 / 03.00.06 / B / BL 锁定 / green / 启动完成。未切槽，未解锁，未刷写。当前目标是验证无 Android 时的恢复能力。

- [最近一次 9008 实测](Android-Root-Lab-firmware/SH-51A/03.00.06/edl-qdl-20261212/README.md)确认芯片查询成功，退出仍靠电源键。关机按键两次未出现 9008。没有证据支持从 9008 切回 B。
- [前期四种启动模式](Android-Root-Lab-firmware/SH-51A/03.00.06/boot-modes-2026-12-12.md)记录两槽均有成功标记，A 的版本未知。没有 03.00.06 原厂完整镜像，03.00.02 压缩包为源码。
- [独立恢复入口核对](Android-Root-Lab-firmware/SH-51A/03.00.06/recovery-review-20261213/README.md)已完成。本机声明 Android 启动控制接口，官方安全模式不能替代选槽。QDL 的 --slot 是存储设备编号。未取得本机锁定状态下可独立选回 B 的证据。
- 下一步需要新的 SH-51A 专用恢复入口或原厂支持资料。保留当前 B 槽，避免重复同一按键试验。
- 重开工作区可用 `./scripts/lab resume` 离线查看最新进度。执行 `./scripts/lab verify` 核验存档，再用 `./scripts/lab status` 复核手机。只有主机在 9008 模式识别到手机时才算进入该模式。黑屏本身不能说明状态。

## 本地记录保护

上次空白的测试报告已根据五份原始记录重建。状态和 USB 事件按天写入 logs/，快照逐文件同步，未完成目录以 .partial 结尾。已用 scripts/test-progress.py 模拟中途停止、重试和校验失败。重要阶段结束后用 ./scripts/checkpoint 生成带 SHA-256 的本地进度归档。
