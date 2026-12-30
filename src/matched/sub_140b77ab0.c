#include <string.h>
extern "C" void sub_140c1cb00(void *);
extern "C" void sub_140c1cb10(void *);
extern "C" void sub_140b79180(void *, void *);
extern "C" void sub_140b77ce0(void *);
extern "C" bool sub_140b77d70(void *);
struct Handle;
struct Obj { virtual void v0(); virtual void v1(); char rc[8]; Handle sub_140b772d0(); };
struct Handle {
    Obj *data; void *ctrl;
    Handle() { memset(this, 0, sizeof(*this)); data = 0; ctrl = 0; }
    Handle(Handle &&o) { Obj *d = o.data; o.data = 0; data = d; void *c = o.ctrl; o.ctrl = 0; ctrl = c; }
    ~Handle() {
        sub_140b79180(ctrl, data);
        Obj *d = data;
        if (d && sub_140b77d70(d->rc)) d->v1();
    }
};
struct Node { void *k; Obj *obj; };
extern "C" Node *sub_140b771f0(void *, void *);
struct sub_140b780c0 {
    Obj *p;
    sub_140b780c0(Obj *o) : p(o) { if (p) sub_140b77ce0(p->rc); }
    ~sub_140b780c0();
};
struct CS { char d[0x10]; void lock() { sub_140c1cb00(this); } void unlock() { sub_140c1cb10(this); } };
struct Guard {
    void *cs;
    Guard(void *c) : cs(c) { sub_140c1cb00(cs); }
    void unlock() { sub_140c1cb10(cs); }
};
struct Self {
    char pad[8];
    CS cs;
    char map[8];
    Handle sub_140b77ab0(void *key);
};
Handle Self::sub_140b77ab0(void *key) {
    CS &g = cs;
    g.lock();
    Node *n = sub_140b771f0(map, &key);
    if (!n) {
        g.unlock();
        return Handle();
    }
    Obj *o = n->obj;
    sub_140b780c0 r(o);
    g.unlock();
    Handle h = o->sub_140b772d0();
    return h;
}
