#include <math.h>
#pragma intrinsic(fabs)
extern __declspec(dllimport) int __cdecl _finite(double);
extern const float g1, g2;
int sub_140eb3620(void *unused, const float *v)
{
    if (!_finite(v[0]) || !_finite(v[1]) || !_finite(v[2])) return 0;
    if ((float)fabs(v[0]) >= g1 || (float)fabs(v[1]) >= g1 || (float)fabs(v[2]) >= g1) return 0;
    if (g2 > v[3]) return 1;
    return 0;
}
