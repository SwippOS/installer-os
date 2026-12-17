#include "swipp/boot_info.h"
#include <string.h>
void boot_info_init(boot_info_t *info, const boot_memory_region_t *regions, uint32_t count){
    if(!info) return;
    memset(info,0,sizeof(*info));
    info->magic=SWIPP_BOOT_MAGIC; info->version=1u;
    info->memory_regions=regions; info->memory_region_count=count;
}
int boot_info_is_valid(const boot_info_t *info){
    return info && info->magic==SWIPP_BOOT_MAGIC && info->version==1u;
}
uint64_t boot_info_usable_bytes(const boot_info_t *info){
    uint64_t total=0; if(!boot_info_is_valid(info)) return 0;
    for(uint32_t i=0;i<info->memory_region_count;i++)
        if(info->memory_regions[i].type==1u) total+=info->memory_regions[i].length;
    return total;
}
