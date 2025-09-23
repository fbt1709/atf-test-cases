/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <arch.h>
#include <assert.h>
#include <drivers/console.h>
#include <drivers/arm/gic_v3.h>
#include <platform.h>
#include <platform_def.h>
#include <drivers/arm/arm_gic.h>

static const mmap_region_t phytium_mmap[] = {
	MAP_REGION_FLAT(GICD_REG_BASE, GIC_SIZE, MT_DEVICE | MT_RW | MT_NS),
	MAP_REGION_FLAT(PHYTIUM_UART_BASE, CONSOLE_SIZE, MT_DEVICE | MT_RW | MT_NS),
	{0}
};

/* Power Domain Tree Descriptor array */
const unsigned char phytium_power_domain_tree_desc[] = {
	/* Number of root nodes */
	1,
	/* Number of clusters */
	PLATFORM_CLUSTER_COUNT,
	/* Number of children for the first cluster node */
	PLATFORM_CORE_COUNT_PER_CLUSTER
};


const unsigned char *tftf_plat_get_pwr_domain_tree_desc(void)
{
	return phytium_power_domain_tree_desc;
}

/*
 * Generate the MPID from the core position.
 */
uint64_t tftf_plat_get_mpidr(unsigned int core_pos)
{
	uint64_t mpid;
	unsigned int coreid, clusterid;

	coreid = core_pos % PLATFORM_CORE_COUNT_PER_CLUSTER;
	clusterid = core_pos / PLATFORM_CLUSTER_COUNT;

	mpid = (coreid << MPIDR_AFF0_SHIFT) | (clusterid << MPIDR_AFF1_SHIFT);

	return mpid;
}

void tftf_plat_arch_setup(void)
{
	tftf_plat_configure_mmu();
}

void tftf_early_platform_setup(void)
{
	console_init(PHYTIUM_UART_BASE, PL011_UART_CLK_IN_HZ,
		PL011_BAUDRATE);
}

void tftf_platform_setup(void)
{
	gicv3_init(GICR_REG_BASE, GICD_REG_BASE);
	arm_gic_setup_global();
	arm_gic_setup_local();
}

const mmap_region_t *tftf_platform_get_mmap(void)
{
	return phytium_mmap;
}
