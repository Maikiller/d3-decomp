#include <math.h>
extern unsigned char *g; float f(void);
int sub_14018f210(void) {
    if (*g & 0x20) return fabsf(1.0f - f()) > 0.001f;
    return 0;
}
