# EAVE65 单模（USB only）固件
#
# 本 keymap = 单模（USB only）；双模（含 BLE 通道键）请用 -km vial_ble。
# 与 vial_ble 的唯一区别：**彻底不编译无线栈**。
#   - BLUETOOTH_ENABLE=no  → builddefs/common_features.mk 不再定义 -DBLUETOOTH_BHQ，
#                            drivers/bluetooth/bhq/* 全部不编；
#   - BLUETOOTH_DRIVER 置空 → kb_common.mk 里 `ifeq (BLUETOOTH_DRIVER,bhq)` 不成立，
#                            bhq_common.c / transport.c / wireless.c / lpm_core.c /
#                            battery.c 全部不编；
#   - eave65.c 里 `#if defined(BLUETOOTH_BHQ)` 的 0x11 配置下发与 bhq_wireless_task()
#                            自动被裁掉，只剩 calibrate_matrix()。
# 适用于板上没贴 CH571 桥的单模板；插 USB 即用，不依赖任何桥。

VIA_ENABLE = yes
VIAL_ENABLE = yes
VIAL_INSECURE = yes
BACKLIGHT_ENABLE = no
KB_DEBUG = no

# —— 关键：关掉无线 ——
BLUETOOTH_ENABLE = no
BLUETOOTH_DRIVER =

# 依赖无线栈的功能一并关闭（显式写出，意图清楚）
KB_LPM_ENABLED = no
KB_CHECK_BATTERY_ENABLED = no

include keyboards/keymagichorse/kb_common/kb_common.mk
