#include "swipp/boot_info.h"
#include "swipp/checksum.h"
#include "swipp/plan.h"
#include "swipp/ui.h"
#include <stdio.h>
#include <string.h>
int main(int argc, char **argv){
    int dry_run = argc>1 && strcmp(argv[1],"--dry-run")==0;
    if(!dry_run){ puts("Only --dry-run is supported; refusing to touch any disk."); return 2; }
    boot_memory_region_t regions[]={{0,512ull*1024*1024,1,0},{512ull*1024*1024,64ull*1024*1024,2,0}};
    boot_info_t info; boot_info_init(&info,regions,2);
    swipp_install_plan_t plan; memset(&plan,0,sizeof(plan));
    plan.dry_run=1; plan.payload_checksum=swipp_checksum("kernel-xnu",10);
    if(disk_plan_build(&plan.disk,4ull*1024*1024*1024)!=SWIPP_OK) return 1;
    if(install_plan_validate(&plan)!=SWIPP_OK||!boot_info_is_valid(&info)) return 1;
    ui_print_wave_banner();
    ui_print_plan_summary(plan.disk.disk_bytes,(unsigned)plan.disk.count);
    const swipp_step_t *steps; size_t n=install_steps(&steps);
    for(size_t i=0;i<n;i++) printf(" %zu. %s%s\n",i+1,steps[i].label,steps[i].destructive?" (destructive)":"");
    printf("Boot handoff: magic SWIP, usable RAM %llu MiB\n",
        (unsigned long long)(boot_info_usable_bytes(&info)/(1024ull*1024ull)));
    return 0;
}
