typedef unsigned __int64 u64;
extern "C" void sub_140175be0(void *);
extern "C" void *sub_140175c00(u64, int, const char *, int);
extern "C" char g_140fea350[];
typedef void (*Release)(void *, void *, int);
extern "C" Release g_140fce128[], g_1412015f0[];
extern "C" void sub_140e13db0(void);
extern "C" void sub_140113190(void *, void *, int);
struct Src {
    void (*invoke)(void);
    Release *ops;
    char storage[0x10];
};
extern "C" bool sub_1401383d0(Src *);
struct Holder : Src {
    Holder(Src &o) {
        Release r = *o.ops;
        r(storage, o.storage, 2);
        invoke = o.invoke;
        ops = o.ops;
        o.invoke = 0;
        o.ops = g_140fce128;
    }
};
struct Callback : Src {
    Callback(Src &s) {
        if (sub_1401383d0(&s)) {
            invoke = 0;
            ops = g_140fce128;
        } else {
            invoke = sub_140e13db0;
            ops = g_1412015f0;
            Holder *p = (Holder *)sub_140175c00(0x20, 8, g_140fea350, 0x3b);
            p->Holder::Holder(s);
            *(void **)storage = p;
        }
    }
    ~Callback() {
        Release r = *ops;
        if (r != sub_140113190)
            r(storage, 0, 0);
    }
};
struct Ret { u64 a; ~Ret(); };
struct Bar { Ret sub_140e08fb0(Callback *); };
struct Foo { Ret sub_140e09e30(Src &src); };
Ret Foo::sub_140e09e30(Src &src) {
    Bar *bar = (Bar *)((char *)this + 0x78);
    Callback cb(src);
    return bar->sub_140e08fb0(&cb);
}
