/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef __PHY_QCOM_QMP_H
#define __PHY_QCOM_QMP_H

#include <linux/errno.h>
#include <linux/kconfig.h>

struct phy;

/*
 * USB3/DP mode the QMP combo PHY is switching to. The PHY notifies its
 * USB controller consumer around an actual lane reconfiguration so the
 * controller can move its USB2 clock to UTMI before the PIPE clock is
 * stopped (DP-only mode) and restore it afterwards.
 */
enum qcom_qmp_usb_mode {
	QCOM_QMP_USB_MODE_USB3_ONLY,
	QCOM_QMP_USB_MODE_USB3DP,
	QCOM_QMP_USB_MODE_DP_ONLY,
	QCOM_QMP_USB_MODE_USB4,
};

/*
 * prepare() is called while the PHY still runs in the old mode, before
 * it is torn down; complete() is called after the PHY runs in @mode.
 * Both may sleep. prepare() runs with the PHY's phy_mutex held, so it
 * must not initialize or exit PHYs. complete() is called exactly once
 * for each successful prepare().
 */
struct qcom_qmp_usb_reconfig_ops {
	void (*prepare)(void *data, enum qcom_qmp_usb_mode mode);
	void (*complete)(void *data, enum qcom_qmp_usb_mode mode);
};

#if IS_REACHABLE(CONFIG_PHY_QCOM_QMP_COMBO)
int qcom_qmp_usb_reconfig_register(struct phy *phy,
		const struct qcom_qmp_usb_reconfig_ops *ops, void *data);
void qcom_qmp_usb_reconfig_unregister(struct phy *phy, void *data);
#else
static inline int qcom_qmp_usb_reconfig_register(struct phy *phy,
		const struct qcom_qmp_usb_reconfig_ops *ops, void *data)
{
	return -EOPNOTSUPP;
}

static inline void qcom_qmp_usb_reconfig_unregister(struct phy *phy, void *data)
{
}
#endif
#endif
