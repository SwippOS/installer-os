#include "swipp/checksum.h"
/* FNV-1a: tiny, deterministic payload fingerprint for the skeleton. */
uint32_t swipp_checksum(const void *data, size_t len){
    const unsigned char *p=(const unsigned char*)data; uint32_t h=2166136261u;
    if(!p) return 0;
    for(size_t i=0;i<len;i++){ h^=p[i]; h*=16777619u; }
    return h;
}
int swipp_checksum_matches(const void *data, size_t len, uint32_t expected){
    return expected!=0 && swipp_checksum(data,len)==expected;
}
