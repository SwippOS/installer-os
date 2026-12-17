#include "swipp/boot_info.h"
#include "swipp/checksum.h"
#include "swipp/plan.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
    boot_memory_region_t r[]={{0,1024,1,0},{1024,512,2,0},{2048,1024,1,0}};
    boot_info_t info; boot_info_init(&info,r,3);
    assert(boot_info_is_valid(&info)); assert(boot_info_usable_bytes(&info)==2048);
    swipp_install_plan_t plan; memset(&plan,0,sizeof(plan));
    assert(disk_plan_build(&plan.disk,64ull*1024*1024)==SWIPP_ERR_TOO_SMALL);
    assert(disk_plan_build(&plan.disk,4ull*1024*1024*1024)==SWIPP_OK);
    assert(plan.disk.count==4);
    plan.disk.parts[1].first_sector=plan.disk.parts[0].first_sector;
    assert(disk_plan_validate(&plan.disk)==SWIPP_ERR_OVERLAP);
    assert(disk_plan_build(&plan.disk,4ull*1024*1024*1024)==SWIPP_OK);
    plan.payload_checksum=swipp_checksum("payload",7); plan.dry_run=1;
    assert(install_plan_validate(&plan)==SWIPP_OK);
    plan.dry_run=0; assert(install_plan_validate(&plan)==SWIPP_ERR_INVALID);
    plan.target_confirmed=1; assert(install_plan_validate(&plan)==SWIPP_OK);
    assert(swipp_checksum_matches("payload",7,plan.payload_checksum));
    const swipp_step_t *s; assert(install_steps(&s)==6);
    puts("installer-os 0.1.0 smoke test passed");
    return 0;
}
