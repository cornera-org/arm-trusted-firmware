#
# SPDX-License-Identifier: BSD-3-Clause
#

ARCH			:=	aarch32
ARM_ARCH_MAJOR		:=	7
ARM_CORTEX_A7		:=	yes
ARM_WITH_NEON		:=	yes

AARCH32_SP		:=	sp_min
SUNXI_CPU_LIB		:=	cortex_a7
SUNXI_PSCI_USE_SCPI	:=	0
SUNXI_SETUP_REGULATORS	:=	0

TF_CFLAGS		+=	-DPLATFORM_MAX_CPUS_PER_CLUSTER=2

# Keep all sections contiguous within SRAM A2.
SEPARATE_NOBITS_REGION	:=	0

BL32_SOURCES		+=	plat/allwinner/t113/sunxi_entry.c

include plat/allwinner/common/allwinner-common.mk
