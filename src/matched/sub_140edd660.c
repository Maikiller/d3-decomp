#include <string.h>
inline bool hb(const char *m, int i) { return (*(const unsigned *)(m + 0x10) & (1u << i)) != 0; }
extern "C" {
void sub_140790f60(void *);
void sub_140790f60(void *);
void sub_140523580(void *);
void sub_140af70a0(void *);
void sub_140edd660(char *m)
{
    if (*(unsigned *)(m + 0x10) & 5) {
        if ((hb(m, 0)) && *(void **)(m + 0x18))
            sub_140790f60(*(void **)(m + 0x18));
        if ((hb(m, 2)) && *(void **)(m + 0x38))
            sub_140790f60(*(void **)(m + 0x38));
    }
    sub_140523580(m + 0x20);
    memset(m + 0x10, 0, 4);
    if (*(void **)(m + 0x8))
        sub_140af70a0(m + 0x8);
}
}
