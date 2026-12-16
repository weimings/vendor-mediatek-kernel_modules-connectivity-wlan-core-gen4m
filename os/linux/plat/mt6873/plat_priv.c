/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2019 MediaTek Inc.
 */
/*
 * Derived from os/linux/plat/mt6873/plat_priv.c of the MediaTek gen4m driver
 * in https://github.com/mt6873-dev/android_kernel_xiaomi_mt6885 (branch
 * cgroup-v2, commit e689a5230db2,
 * drivers/misc/mediatek/connectivity/wlan/core/gen4m).
 * Modified 2026-12-15 for Xiaomi atom on Linux 7.3: kept the EMI MPU setup and
 * the firmware flavor ("b", WIFI_RAM_CODE_soc2_0_3b_1.bin); the CPU boost
 * hooks use the driver defaults.
 */

#include "precomp.h"
#include <memory/mediatek/emi.h>

#define WIFI_EMI_MEM_OFFSET	0x1D0000
#define WIFI_EMI_MEM_SIZE	0x140000
#define DOMAIN_AP		0
#define DOMAIN_CONN		2

int32_t kalGetFwFlavorByPlat(uint8_t *flavor)
{
	*flavor = 'b';
	return 1;
}

void kalSetEmiMpuProtection(phys_addr_t emiPhyBase, bool enable)
{
	struct emimpu_region_t region;
	unsigned long long start = emiPhyBase + WIFI_EMI_MEM_OFFSET;
	unsigned long long end = emiPhyBase + WIFI_EMI_MEM_OFFSET +
			WIFI_EMI_MEM_SIZE - 1;
	int ret;

	DBGLOG(INIT, INFO, "emiPhyBase: 0x%llx, enable: %d\n",
	       (unsigned long long)emiPhyBase, enable);

	ret = mtk_emimpu_init_region(&region, 26);
	if (ret) {
		DBGLOG(INIT, ERROR, "mtk_emimpu_init_region failed, ret: %d\n",
		       ret);
		return;
	}
	mtk_emimpu_set_addr(&region, start, end);
	mtk_emimpu_set_apc(&region, DOMAIN_AP, MTK_EMIMPU_NO_PROTECTION);
	mtk_emimpu_set_apc(&region, DOMAIN_CONN, MTK_EMIMPU_NO_PROTECTION);
	mtk_emimpu_lock_region(&region,
			       enable ? MTK_EMIMPU_LOCK : MTK_EMIMPU_UNLOCK);
	ret = mtk_emimpu_set_protection(&region);
	if (ret)
		DBGLOG(INIT, ERROR,
		       "mtk_emimpu_set_protection failed, ret: %d\n", ret);
	mtk_emimpu_free_region(&region);
}

void kalSetDrvEmiMpuProtection(phys_addr_t emiPhyBase, uint32_t offset,
			       uint32_t size)
{
	struct emimpu_region_t region;
	unsigned long long start = emiPhyBase + offset;
	unsigned long long end = emiPhyBase + offset + size - 1;
	int ret;

	DBGLOG(INIT, INFO, "emiPhyBase: 0x%llx, offset: %u, size: %u\n",
	       (unsigned long long)emiPhyBase, offset, size);

	ret = mtk_emimpu_init_region(&region, 18);
	if (ret) {
		DBGLOG(INIT, ERROR, "mtk_emimpu_init_region failed, ret: %d\n",
		       ret);
		return;
	}
	mtk_emimpu_set_addr(&region, start, end);
	mtk_emimpu_set_apc(&region, DOMAIN_AP, MTK_EMIMPU_NO_PROTECTION);
	mtk_emimpu_set_apc(&region, DOMAIN_CONN, MTK_EMIMPU_NO_PROTECTION);
	mtk_emimpu_lock_region(&region, MTK_EMIMPU_LOCK);
	ret = mtk_emimpu_set_protection(&region);
	if (ret)
		DBGLOG(INIT, ERROR,
		       "mtk_emimpu_set_protection failed, ret: %d\n", ret);
	mtk_emimpu_free_region(&region);
}
