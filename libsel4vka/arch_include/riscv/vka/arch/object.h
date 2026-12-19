/*
 * Copyright 2018, Data61, CSIRO (ABN 41 687 119 230)
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */
#pragma once

#include <vka/vka.h>
#include <vka/kobject_t.h>
#include <utils/util.h>

#ifdef CONFIG_RISCV_HYPERVISOR_SUPPORT
static inline int vka_alloc_vcpu(vka_t *vka, vka_object_t *result)
{
    return vka_alloc_object(vka, seL4_RISCV_VCPUObject, seL4_VCPUBits, result);
}

LEAKY(vcpu)
#endif

static inline int vka_alloc_vspace_root(vka_t *vka, vka_object_t *result)
{
#ifdef CONFIG_RISCV_HYPERVISOR_SUPPORT
    /* A thread's VSpace is a G-stage table, whose Sv39x4 root is 16 KiB */
    return vka_alloc_object(vka, seL4_RISCV_VSpaceObject, seL4_VSpaceBits, result);
#else
    return vka_alloc_object(vka, kobject_get_type(KOBJECT_PAGE_TABLE, 0), seL4_PageTableBits, result);
#endif
}


static inline unsigned long
vka_arch_get_object_size(seL4_Word objectType)
{
    switch (objectType) {
    case seL4_RISCV_4K_Page:
        return seL4_PageBits;
    case seL4_RISCV_Mega_Page:
        return seL4_LargePageBits;
#if CONFIG_PT_LEVELS > 2
    case seL4_RISCV_Giga_Page:
        return seL4_HugePageBits;
#endif
#if CONFIG_PT_LEVELS > 3
    case seL4_RISCV_Tera_Page:
        return seL4_TeraPageBits;
#endif
    case seL4_RISCV_PageTableObject:
        return seL4_PageTableBits;
#ifdef CONFIG_RISCV_HYPERVISOR_SUPPORT
    case seL4_RISCV_VSpaceObject:
        return seL4_VSpaceBits;
    case seL4_RISCV_VCPUObject:
        return seL4_VCPUBits;
#endif

    default:
         ZF_LOGE("Unknown object type %ld", (long)objectType);
         return -1;
    }
}

