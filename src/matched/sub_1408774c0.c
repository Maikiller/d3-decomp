#include <string.h>
inline bool hb(const char *m, int i) { return (*(const unsigned *)(m + 0x10) & (1u << i)) != 0; }
extern "C" {
void sub_140877300(void *);
void sub_140af70a0(void *);
void sub_1408774c0(char *m)
{
    if (*(unsigned char *)(m + 0x10) & 7) {
        memset(m + 0x18, 0, 8);
        if ((hb(m, 2)) && *(void **)(m + 0x20))
            sub_140877300(*(void **)(m + 0x20));
    }
    memset(m + 0x10, 0, 4);
    if (*(void **)(m + 0x8))
        sub_140af70a0(m + 0x8);
}
}
