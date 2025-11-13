/*
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef SUNXI_T113_CPUCFG_H
#define SUNXI_T113_CPUCFG_H

#include <stdbool.h>

#include <sunxi_cpucfg_ncat.h>

#define SUNXI_R_CPUCFG_SOFT_ENTRY_REG	(SUNXI_R_CPUCFG_BASE + 0x01c8)

static inline bool sunxi_cpucfg_has_per_cluster_regs(void)
{
	return true;
}

#endif /* SUNXI_T113_CPUCFG_H */
