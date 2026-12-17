#ifndef SWIPP_PLAN_H
#define SWIPP_PLAN_H
#include "swipp/disk.h"
typedef enum { STEP_PARTITION=1, STEP_FORMAT, STEP_COPY_KERNEL, STEP_COPY_SYSTEM, STEP_WRITE_BOOT, STEP_VERIFY } swipp_step_kind_t;
typedef struct { swipp_step_kind_t kind; const char *label; int destructive; } swipp_step_t;
typedef struct { swipp_disk_plan_t disk; uint32_t payload_checksum; int dry_run; int target_confirmed; } swipp_install_plan_t;
size_t install_steps(const swipp_step_t **out);
swipp_status_t install_plan_validate(const swipp_install_plan_t *plan);
#endif
