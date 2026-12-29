#include <string.h>
extern "C" void sub_140af70a0(void *);
extern "C" void sub_1407909f0(void *);
struct M {
    void *vt; void *meta; unsigned has[1]; int pad; void *sub; void *v; char b;
    bool has_sub() const { return (has[0] & 1u) != 0; }
    void Clear() {
        if (has[0] & 7u) {
            memset(&v, 0, 9);
            if (has_sub() && sub) sub_1407909f0(sub);
        }
        memset(has, 0, sizeof(has));
        if (meta) sub_140af70a0(&meta);
    }
};
extern "C" void sub_140f007e0(M *m) { m->Clear(); }
