#include <stdint.h>

/* Default map marker coordinates. Preserve load/store order for overlap. */
void sub_1408f6e30(void *self, void *ctx, const uint32_t *in, uint32_t *out)
{
    (void)self;
    (void)ctx;
    out[0] = in[4];
    out[1] = in[5];
    out[2] = in[6];
    out[3] = UINT32_C(0x41f00000);
}
