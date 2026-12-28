typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
#include <string.h>
typedef struct { const char **names; } X;
typedef struct { char p[0x238]; int n; char q[4]; const char **names; } S;
int sub_140d84b30(S *s, const char *name) {
    int i;
    for (i = 0; i < s->n; i++)
        if (strcmp(name, s->names[i]) == 0) return i;
    return 0;
}
