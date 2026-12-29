#include <string.h>
void sub_140790f60(void *);
void sub_140523580(void *);
void sub_140af70a0(void **);
struct Msg {
    unsigned has[1];
    bool has_a() const { return (has[0] & 1u) != 0; }
    bool has_b() const { return (has[0] & 2u) != 0; }
};
void sub_1409942a0(char *p) {
    Msg *f = (Msg *)(p + 0x10);
    if (f->has[0] & 3) {
        if (f->has_a()) {
            void *first = *(void **)(p + 0x18);
            if (first) sub_140790f60(first);
        }
        if (f->has_b()) {
            void *second = *(void **)(p + 0x20);
            if (second) sub_140790f60(second);
        }
    }
    sub_140523580(p + 0x28);
    memset(f->has, 0, sizeof(f->has));
    void **v = (void **)(p + 0x8);
    if (*v) sub_140af70a0(v);
}
