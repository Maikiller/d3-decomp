#include <string.h>
extern "C" void sub_140938c10(void *);
extern "C" void sub_140790f60(void *);
extern "C" void sub_140af70a0(void *);
__forceinline bool Has(char *self, int i) { return (*(unsigned *)(self + 0x10) & (1u << i)) != 0; }
extern "C" void sub_140f008f0(char *self)
{
    if (*(unsigned *)(self + 0x10) & 0xf) {
        if (Has(self, 0)) { void *m = *(void **)(self + 0x18); if (m) sub_140938c10(m); }
        *(__int64 *)(self + 0x20) = 0;
        if (Has(self, 2)) { void *m = *(void **)(self + 0x28); if (m) sub_140790f60(m); }
        *(char *)(self + 0x30) = 0;
    }
    memset(self + 0x10, 0, 4);
    void **u = (void **)(self + 0x8);
    if (*u) sub_140af70a0(u);
}
