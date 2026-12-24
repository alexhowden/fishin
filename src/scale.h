#ifndef SCALE_H
#define SCALE_H
#include <stdint.h>

void scale_2x(const uint32_t *src, int src_w, int src_h, int src_pitch, uint32_t *dst, int dst_pitch);

#endif
