#include <stdint.h>
typedef struct { const char *ptr; uint64_t len; } D3TextView;
extern int32_t sub_140175c80(const char *, uint64_t, uint64_t, uint64_t,
                            const char *, uint64_t);
uint32_t sub_140175c50(const D3TextView *a, const D3TextView *b) {
    return (uint32_t)sub_140175c80(a->ptr, a->len, 0, a->len, b->ptr, b->len) >> 31;
}
