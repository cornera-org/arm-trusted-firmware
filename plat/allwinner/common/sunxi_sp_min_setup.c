/*
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <assert.h>

#include <libfdt.h>

#include <platform_def.h>

#include <arch_helpers.h>
#include <bl32/sp_min/platform_sp_min.h>
#include <common/debug.h>
#include <drivers/arm/gicv2.h>
#include <drivers/console.h>
#include <drivers/generic_delay_timer.h>
#include <drivers/ti/uart/uart_16550.h>
#include <lib/mmio.h>
#include <plat/common/platform.h>

#include <sunxi_def.h>
#include <sunxi_mmap.h>
#include <sunxi_private.h>

static entry_point_info_t bl33_image_ep_info;
static console_t console;
static void *fdt;

static const gicv2_driver_data_t sunxi_gic_data = {
	.gicd_base = SUNXI_GICD_BASE,
	.gicc_base = SUNXI_GICC_BASE,
};

static void sunxi_find_dtb(void)
{
	uint64_t *u_boot_base = (void *)SUNXI_BL33_VIRT_BASE;

	for (unsigned int i = 0; i < 2048 / sizeof(uint64_t); i++) {
		void *dtb_base;

		if (u_boot_base[i] != PRELOADED_BL33_BASE) {
			continue;
		}

		if (u_boot_base[i + 1] >= 256U * 1024U * 1024U) {
			continue;
		}

		dtb_base = (char *)u_boot_base + u_boot_base[i + 1];

		if (fdt_check_header(dtb_base) == 0) {
			fdt = dtb_base;
			return;
		}
	}
}

void sp_min_early_platform_setup2(u_register_t arg0, u_register_t arg1,
				  u_register_t arg2, u_register_t arg3)
{
	(void)arg0;
	(void)arg1;
	(void)arg2;
	(void)arg3;

	console_16550_register(SUNXI_CONSOLE_BASE, SUNXI_CONSOLE_CLK_IN_HZ,
			       SUNXI_CONSOLE_BAUDRATE, &console);

	write_scr(0);
	write_nsacr(0x0c00);

	SET_PARAM_HEAD(&bl33_image_ep_info, PARAM_EP, VERSION_1, 0);
	bl33_image_ep_info.pc = PRELOADED_BL33_BASE;
	bl33_image_ep_info.spsr = SPSR_MODE32(MODE32_svc, SPSR_T_ARM,
					      SPSR_E_LITTLE, SPSR_AIF_MASK);
	SET_SECURITY_STATE(bl33_image_ep_info.h.attr, NON_SECURE);
}

void sp_min_plat_arch_setup(void)
{
	sunxi_configure_mmu_svc_mon();
}

void sp_min_platform_setup(void)
{
	const char *soc_name;
	uint16_t soc_id = sunxi_read_soc_id();

	switch (soc_id) {
	case SUNXI_SOC_A64:
		soc_name = "A64/H64/R18";
		break;
	case SUNXI_SOC_H5:
		soc_name = "H5";
		break;
	case SUNXI_SOC_H6:
		soc_name = "H6";
		break;
	case SUNXI_SOC_H616:
		soc_name = "H616";
		break;
	case SUNXI_SOC_R329:
		soc_name = "R329";
		break;
	default:
		soc_name = "unknown";
		break;
	}
	NOTICE("SP_MIN: Detected Allwinner %s SoC (%04x)\n", soc_name, soc_id);

	generic_delay_timer_init();

	sunxi_find_dtb();
	if (fdt != NULL) {
		const char *model;
		int length;

		model = fdt_getprop(fdt, 0, "model", &length);
		NOTICE("SP_MIN: Found U-Boot DTB at %p, model: %s\n", fdt,
		       model ?: "unknown");
	} else {
		NOTICE("SP_MIN: No DTB found.\n");
	}

	gicv2_driver_init(&sunxi_gic_data);
	gicv2_distif_init();
	gicv2_pcpu_distif_init();
	gicv2_cpuif_enable();

	sunxi_security_setup();

	if (soc_id == SUNXI_SOC_A64) {
		mmio_write_32(SUNXI_CCU_BASE + 0x54, 0x00003180);
	}

	if (soc_id == SUNXI_SOC_A64 || soc_id == SUNXI_SOC_H5) {
		mmio_write_32(SUNXI_CCU_BASE + 0x5c, 0x1);
	}

	sunxi_pmic_setup(soc_id, fdt);

	INFO("SP_MIN: Platform setup done\n");
}

void sp_min_plat_runtime_setup(void)
{
	sunxi_prepare_dtb(fdt);
}

entry_point_info_t *sp_min_plat_get_bl33_ep_info(void)
{
	if (bl33_image_ep_info.pc == 0U) {
		return NULL;
	}

	return &bl33_image_ep_info;
}
