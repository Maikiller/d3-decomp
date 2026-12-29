typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
extern "C" void sub_140175470(void *);
struct sub_140b326c0 {
    char data[0xc98];
    sub_140b326c0(void *);
    void *operator new(u64 n) { return sub_140175460(n); }
    void operator delete(void *p) { sub_140175470(p); }
};
struct Object { virtual ~Object(); };
extern "C" bool sub_140b368e0(void *);
struct Ptr {
    sub_140b326c0 *p;
    Ptr(sub_140b326c0 *o) : p(o) {}
    Ptr(Ptr &&o) : p(o.p) { o.p = 0; }
    ~Ptr();
};
extern "C" Object *sub_140299040(Ptr *, void **);
Ptr sub_140b341c0(void *source)
{
    Ptr r(new sub_140b326c0(source));
    sub_140b326c0 *const &obj = r.p;
    if (!sub_140b368e0(obj)) {
        void *empty = 0;
        delete sub_140299040(&r, &empty);
    }
    return r;
}
