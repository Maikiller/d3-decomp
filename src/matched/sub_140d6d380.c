typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
#include <string.h>
typedef struct { u64 flags; const char *name; } C;
typedef struct { C *clazz; } M;
typedef struct { char p[0x14]; u32 num; M *modules[32]; } L;
M *sub_140d6d380(L *library, const char *name) {
    M *result = 0;
    M **cur, **limit;
    if (!library || !name) return result;
    cur = library->modules;
    limit = cur + library->num;
    for (; cur < limit; cur++)
        if (strcmp(cur[0]->clazz->name, name) == 0) { result = cur[0]; break; }
    return result;
}
