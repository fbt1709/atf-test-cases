#
# Copyright (c) 2018-2025, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#

PHYTIUM_PATH	:=	plat/phytium/phytium_d3000

PLAT_INCLUDES	:=	-I${PHYTIUM_PATH}/include/

PLAT_SOURCES	:=	${PHYTIUM_PATH}/phytium_setup.c		\
			${PHYTIUM_PATH}/phytium_pwr_state.c		\
			${PHYTIUM_PATH}/aarch64/plat_helpers.S		\
			drivers/arm/pl011/${ARCH}/pl011_console.S	\
			drivers/arm/timer/system_timer.c		\
			drivers/arm/timer/private_timer.c		\
			drivers/console/console.c			\
			plat/arm/common/arm_timers.c

ENABLE_ASSERTIONS	:=	1

TFTF_CFLAGS		+= -Wno-maybe-uninitialized