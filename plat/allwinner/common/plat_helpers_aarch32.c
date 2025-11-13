// SPDX-License-Identifier: BSD-3-Clause

#include <stdint.h>

#include <arch_helpers.h>
#include <plat/common/common_def.h>
#include <plat/common/platform.h>

#include <platform_def.h>
#include <sunxi_def.h>

extern int console_16550_core_init(uintptr_t baseaddr, uint32_t clock,
				   uint32_t baud);
extern int console_16550_core_putc(int c, uintptr_t baseaddr);

int plat_crash_console_init(void)
{
	return console_16550_core_init(SUNXI_CONSOLE_BASE,
				       SUNXI_CONSOLE_CLK_IN_HZ,
				       SUNXI_CONSOLE_BAUDRATE);
}

int plat_crash_console_putc(int c)
{
	return console_16550_core_putc(c, SUNXI_CONSOLE_BASE);
}

void plat_crash_console_flush(void)
{
}

uint32_t plat_my_core_pos(void)
{
	return plat_core_pos_by_mpidr(read_mpidr());
}

void platform_mem_init(void)
{
}

void plat_report_exception(uint32_t exception_type)
{
	(void)exception_type;
}
