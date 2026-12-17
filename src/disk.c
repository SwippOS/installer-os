#include "swipp/disk.h"
#include <string.h>
static void set_part(swipp_partition_t *p, swipp_partition_kind_t k, uint64_t first, uint64_t count, const char *name){
    p->kind=k; p->first_sector=first; p->sector_count=count;
    strncpy(p->name,name,sizeof(p->name)-1); p->name[sizeof(p->name)-1]='\0';
}
swipp_status_t disk_plan_build(swipp_disk_plan_t *plan, uint64_t disk_bytes){
    if(!plan) return SWIPP_ERR_INVALID;
    if(disk_bytes<SWIPP_MIN_DISK_BYTES) return SWIPP_ERR_TOO_SMALL;
    memset(plan,0,sizeof(*plan)); plan->disk_bytes=disk_bytes;
    uint64_t total=disk_bytes/SWIPP_SECTOR_SIZE;
    uint64_t efi=256ull*1024*1024/SWIPP_SECTOR_SIZE;
    uint64_t kernel=128ull*1024*1024/SWIPP_SECTOR_SIZE;
    uint64_t rest=total-2048-efi-kernel-2048;
    uint64_t system=rest/2, data=rest-system;
    uint64_t at=2048;
    set_part(&plan->parts[0],PART_EFI,at,efi,"EFI"); at+=efi;
    set_part(&plan->parts[1],PART_KERNEL,at,kernel,"KERNEL"); at+=kernel;
    set_part(&plan->parts[2],PART_SYSTEM,at,system,"SYSTEM"); at+=system;
    set_part(&plan->parts[3],PART_DATA,at,data,"DATA");
    plan->count=4;
    return disk_plan_validate(plan);
}
swipp_status_t disk_plan_validate(const swipp_disk_plan_t *plan){
    if(!plan||plan->count==0||plan->count>4) return SWIPP_ERR_INVALID;
    uint64_t total=plan->disk_bytes/SWIPP_SECTOR_SIZE, prev_end=0;
    for(size_t i=0;i<plan->count;i++){
        const swipp_partition_t *p=&plan->parts[i];
        if(p->sector_count==0||p->first_sector<prev_end) return SWIPP_ERR_OVERLAP;
        if(p->first_sector+p->sector_count>total) return SWIPP_ERR_TOO_SMALL;
        prev_end=p->first_sector+p->sector_count;
    }
    return SWIPP_OK;
}
