#include <string.h>
extern const char g_141193d10[16];
typedef void (*Method)(void*);
int sub_14016dbc0(Method **p, const void *id, void **out) {
    if (!memcmp(id, g_141193d10, 16)) {
        *out = p;
        (*p)[1](p);
        return 0;
    }
    return 0x80004002;
}
