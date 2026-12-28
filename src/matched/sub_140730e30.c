#include <stddef.h>
#include <stdint.h>

struct DotSno {
    unsigned char pad[0x50];
    uint32_t value;
};
typedef char DotSnoValueOffset[(offsetof(struct DotSno, value) == 0x50) ? 1 : -1];

/* DT_SNO callback. The second argument must address a live object exposing
   the initialized uint32_t field at byte offset 0x50. */
uint32_t sub_140730e30(void *a, const struct DotSno *s) {
    (void)a;
    return s->value;
}
