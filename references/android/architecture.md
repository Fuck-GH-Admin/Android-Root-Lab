# Android 平台架构基础文献

核查日期：2026-12-12。以下 AOSP 官方文档用于理解本机基线，现代 AOSP 的通用架构说明不能直接视作 2020 年设备的实现细节。

| 主题 | 原始文档 | 与研究的关系 |
| --- | --- | --- |
| 分区 | [Partitions overview](https://source.android.com/docs/core/architecture/partitions) | 区分系统、Vendor、启动相关分区；实际布局仍需机型证据 |
| 启动状态 | [Device state](https://source.android.com/docs/security/features/verifiedboot/device-state) | 锁定与解锁状态定义、数据保护 |
| 启动验证 | [Verified Boot](https://source.android.com/docs/security/features/verifiedboot/verified-boot) | 启动链及完整性验证 |
| 启动状态报告 | [Boot flow](https://source.android.com/docs/security/features/verifiedboot/boot-flow) | green、yellow、orange 状态含义 |
| A/B | [A/B updates](https://source.android.com/docs/core/ota/ab) | OTA 槽位与更新可靠性；不保证任意变更可恢复 |
| 动态分区 | [Dynamic partitions](https://source.android.com/docs/core/ota/dynamic_partitions/implement) | 逻辑分区和物理分区的差异 |
| Treble / GSI | [Shared system image](https://source.android.com/docs/core/architecture/partitions/shared-system-image) | 系统与 Vendor 接口分离；不能单凭 Treble 证明 GSI 可用 |
| VNDK | [Enable VNDK](https://source.android.com/docs/core/architecture/vndk/enabling) | 系统与 Vendor 库接口关系 |
| 内核 | [Android common kernels](https://source.android.com/docs/core/architecture/kernel/android-common) | ACK、GKI、KMI 与版本关系；不能把较新 GKI 当作本机内核 |
| SELinux | [SELinux in Android](https://source.android.com/docs/security/features/selinux) | 强制访问控制独立于传统 UID 权限 |
| SELinux | [SELinux concepts](https://source.android.com/docs/security/features/selinux/concepts) | Enforcing、域、类型和策略语义 |
| SELinux | [Build SELinux policy](https://source.android.com/docs/security/features/selinux/build) | 平台及 Vendor 策略分离 |
| 显示 | [Multiple refresh rate](https://source.android.com/docs/core/graphics/multiple-refresh-rate) | Composer HAL、DisplayManager、SurfaceFlinger 的角色；高刷新率需功能实测 |

## 本机解释

SH-51A 采集时报告 locked/green、SELinux Enforcing、dm-verity enforcing、A/B、动态分区、Treble true，Vendor API/VNDK 30。这里描述的是启动完整性及运行时安全机制，不是已经取得 Root 的证据；系统 API 31 与 Vendor API 30 的组合也不能单独证明第三方 ROM 兼容性。

显示模式列表仅说明系统识别的模式；实际刷新率、色彩/HDR、触控和性能应分别记录。
