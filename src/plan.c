#include "swipp/plan.h"
static const swipp_step_t steps[]={
 {STEP_PARTITION,"Create the partition layout",1},
 {STEP_FORMAT,"Format EFI, kernel, system and data partitions",1},
 {STEP_COPY_KERNEL,"Copy kernel-xnu to the kernel partition",0},
 {STEP_COPY_SYSTEM,"Copy the SwippOS system payload",0},
 {STEP_WRITE_BOOT,"Write boot configuration and boot_info handoff",0},
 {STEP_VERIFY,"Verify payload checksum and boot contract",0},
};
size_t install_steps(const swipp_step_t **out){ if(out) *out=steps; return sizeof(steps)/sizeof(steps[0]); }
swipp_status_t install_plan_validate(const swipp_install_plan_t *plan){
    if(!plan) return SWIPP_ERR_INVALID;
    swipp_status_t s=disk_plan_validate(&plan->disk); if(s!=SWIPP_OK) return s;
    if(plan->payload_checksum==0) return SWIPP_ERR_CHECKSUM;
    /* Real writes need explicit confirmation; dry-run never writes. */
    if(!plan->dry_run && !plan->target_confirmed) return SWIPP_ERR_INVALID;
    return SWIPP_OK;
}
