#ifndef SWIPP_DISK_H
#define SWIPP_DISK_H
#include "swipp/installer.h"
#define SWIPP_SECTOR_SIZE 512u
#define SWIPP_MIN_DISK_BYTES (512ull*1024*1024)
typedef enum { PART_EFI=1, PART_KERNEL=2, PART_SYSTEM=3, PART_DATA=4 } swipp_partition_kind_t;
typedef struct { swipp_partition_kind_t kind; uint64_t first_sector; uint64_t sector_count; char name[24]; } swipp_partition_t;
typedef struct { uint64_t disk_bytes; swipp_partition_t parts[4]; size_t count; } swipp_disk_plan_t;
swipp_status_t disk_plan_build(swipp_disk_plan_t *plan, uint64_t disk_bytes);
swipp_status_t disk_plan_validate(const swipp_disk_plan_t *plan);
#endif
