extern "C" void *sub_140175460(unsigned __int64);
struct Obj;
struct Listener;
struct Entry { virtual Listener *get(); };
struct Reg { virtual void v0(); virtual void v1(); virtual Entry *find(int); };
extern "C" Reg *sub_140920bb0();
extern "C" void sub_14090d180(Listener *, unsigned __int64, Obj *);
extern "C" char g_14120dd08[], g_14121ad90[];
typedef void (*F)(void *, void *, int);
struct Cb { void *ptr; F *mgr; char s[0x10]; };
struct Base { void *vt; __forceinline Base() { *(void *volatile *)this = g_14120dd08; *(void *volatile *)this = g_14121ad90; } };
struct Obj : Base {
    unsigned id; unsigned type;
    void *ptr; F *mgr; char s[0x10];
    __forceinline Obj(Cb *c) {
        id = 0x9da8116b; type = 0x1;
        F f = *c->mgr;
        f(s, c->s, 1);
        ptr = c->ptr;
        mgr = c->mgr;
    }
    __forceinline void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
extern "C" void sub_140f2de00(int key, Cb *cb)
{
    Entry *e = sub_140920bb0()->find(key);
    if (e) {
        Listener *l = e->get();
        if (l) sub_14090d180(l, 0x9da8116bc0000001ui64, new Obj(cb));
    }
}
