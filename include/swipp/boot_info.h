#ifndef SWIPP_BOOT_INFO_H
#define SWIPP_BOOT_INFO_H
#include "swipp/installer.h"
/* Shared contract with SwippOS/kernel-xnu boot/boot_info.h. Keep in sync. */
#define SWIPP_BOOT_MAGIC 0x53574950u /* "SWIP" */
typedef struct { uint64_t base; uint64_t length; uint32_t type; uint32_t reserved; } boot_memory_region_t;
typedef struct {
    uint32_t magic; uint32_t version;
    uint64_t framebuffer_base; uint32_t framebuffer_width; uint32_t framebuffer_height;
    uint32_t memory_region_count; const boot_memory_region_t *memory_regions;
} boot_info_t;
void boot_info_init(boot_info_t *info, const boot_memory_region_t *regions, uint32_t count);
int boot_info_is_valid(const boot_info_t *info);
uint64_t boot_info_usable_bytes(const boot_info_t *info);
#endif
