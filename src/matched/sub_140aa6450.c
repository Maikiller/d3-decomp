typedef unsigned __int64 size_t;
extern "C" void *sub_140175460(size_t);
extern "C" void sub_140175470(void *, size_t);
struct T { char d[0x20]; };
extern "C" void sub_140aa6ed0(T *, void *);
struct Rep {
    virtual void destroy();
    int uses, weaks;
    Rep() : uses(1), weaks(1) {}
};
struct Obj : Rep {
    T t;
    Obj(void *x) { sub_140aa6ed0(&t, x); }
    static void *operator new(size_t n) { return sub_140175460(n); }
    static void operator delete(void *p, size_t n) { sub_140175470(p, n); }
    virtual void destroy();
};
struct SP { T *p; Rep *r; SP(Obj *o) : p(&o->t), r(o) {} ~SP(); };
extern "C" SP sub_140aa6450(void *x) {
    return SP(new Obj(x));
}
