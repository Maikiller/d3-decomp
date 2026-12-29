#include <string.h>
extern "C" void sub_140af70a0(void *);
struct String { char *data; __int64 length; };
extern "C" String *g_14180aec8;
extern "C" void sub_140790f60(void *), sub_140790f60(void *);
struct Meta {
    void *ptr;
    void clear() { if (ptr) sub_140af70a0(this); }
};
struct Msg {
    bool has(int i) { return (*bits() & (1u << i)) != 0; }
    unsigned *bits() { return (unsigned *)((char *)this + 0x10); }
    void f() {
        char *p = (char *)this;
        if (*bits() & 0x7) {
            if (has(0)) {
                if (*(void **)(p + 0x18))
                    sub_140790f60(*(void **)(p + 0x18));
            }
            if (has(1)) {
                if (*(void **)(p + 0x20))
                    sub_140790f60(*(void **)(p + 0x20));
            }
            if (has(2)) {
                String *s = *(String **)(p + 0x28);
                if (s != g_14180aec8) {
                    *s->data = 0;
                    s->length = 0;
                }
            }
        }
        memset(bits(), 0, 4);
        ((Meta *)(p + 0x8))->clear();
    }
};
extern "C" void sub_140f00b40(Msg *p) { p->f(); }
