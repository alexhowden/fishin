// headers
#include "scale.h"
#include <stdint.h>

void scale_2x(const uint32_t *src, int src_w, int src_h, int src_pitch, uint32_t *dst, int dst_pitch) {
	for (int r = 0; r < src_h; ++r) {
		for (int c = 0; c < src_w; ++c) {
			uint32_t src_pixel = (src)[r * (src_pitch / 4) + c];
			int dst_row = dst_pitch / 4;
			(dst)[2 * (r * dst_row + c)] = src_pixel;
			(dst)[2 * (r * dst_row + c) + 1] = src_pixel;
			(dst)[2 * (r * dst_row + c) + dst_row] = src_pixel;
			(dst)[2 * (r * dst_row + c) + dst_row + 1] = src_pixel;
		}
	}
}
