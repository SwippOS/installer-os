#ifndef SWIPP_INSTALLER_H
#define SWIPP_INSTALLER_H
#include <stddef.h>
#include <stdint.h>
typedef enum { SWIPP_OK=0, SWIPP_ERR_INVALID=-1, SWIPP_ERR_TOO_SMALL=-2, SWIPP_ERR_OVERLAP=-3, SWIPP_ERR_CHECKSUM=-4 } swipp_status_t;
#endif
