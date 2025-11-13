/*
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdint.h>

#include <lib/mmio.h>

#include <sunxi_cpucfg.h>

void sunxi_program_cpu_entry(unsigned int cpu, uintptr_t sec_entrypoint)
{
	(void)cpu;

	mmio_write_32(SUNXI_R_CPUCFG_SOFT_ENTRY_REG,
		      (uint32_t)sec_entrypoint);
}
