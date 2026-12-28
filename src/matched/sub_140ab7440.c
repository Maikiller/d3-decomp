#include <stdint.h>
typedef struct { const char *ptr; uint64_t len; } D3TextView;
extern int32_t sub_140a81a40(const char *, uint64_t, uint64_t, uint64_t,
                            const char *, uint64_t);
uint32_t sub_140ab7440(const D3TextView *a, const D3TextView *b) {
    return (uint32_t)sub_140a81a40(a->ptr, a->len, 0, a->len, b->ptr, b->len) >> 31;
}
