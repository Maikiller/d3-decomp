#include <string.h>
extern "C" void sub_140af70a0(void *), sub_1409ce550(void *), sub_1407909f0(void *), sub_1407909f0(void *);
struct M {
    void *vt; void *meta; unsigned has[1]; int pad; void *a; void *b; void *c;
    bool ha() const { return (has[0] & 1u) != 0; }
    bool hb() const { return (has[0] & 2u) != 0; }
    bool hc() const { return (has[0] & 4u) != 0; }
};
extern "C" void sub_1409cea70(M *m) {
    if (m->has[0] & 7u) {
        if (m->ha() && m->a) sub_1409ce550(m->a);
        if (m->hb() && m->b) sub_1407909f0(m->b);
        if (m->hc() && m->c) sub_1407909f0(m->c);
    }
    memset(m->has, 0, sizeof(m->has));
    if (m->meta)
        sub_140af70a0(&m->meta);
}
