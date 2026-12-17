#ifndef SWIPP_CHECKSUM_H
#define SWIPP_CHECKSUM_H
#include "swipp/installer.h"
uint32_t swipp_checksum(const void *data, size_t len);
int swipp_checksum_matches(const void *data, size_t len, uint32_t expected);
#endif
