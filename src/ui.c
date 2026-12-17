#include "swipp/ui.h"
#include <stdio.h>
void ui_print_wave_banner(void){
    puts("  ~  SwippOS installer  ~");
    puts(" ~~~  dry-run, no disk writes  ~~~");
}
void ui_print_plan_summary(unsigned long long disk_bytes, unsigned parts){
    printf("Plan: %llu MiB disk, %u partitions\n", disk_bytes/(1024ull*1024ull), parts);
}
