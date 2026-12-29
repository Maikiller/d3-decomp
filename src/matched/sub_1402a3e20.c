extern "C" int sub_140120230(void *);
extern "C" void sub_140175470(void *);
typedef void (*Fn)(void *, int);
struct Ref {
    char *p;
    Ref() : p(0) {}
    __forceinline void take(char **from) { char *t = *from; p = t; *from = 0; }
    __forceinline void call(int a) { (p ? *(Fn *)p : 0)(p + 0x18, a); }
    ~Ref() {
        if (p) {
            if (!sub_140120230(p + 0x10)) {
                (*(void (**)(void *))(p + 8))(p + 0x18);
                sub_140175470(p);
            }
            p = 0;
        }
    }
};
extern "C" void sub_1402a3e20(char *self) {
    int all = 1;
    for (unsigned __int64 i = 0; i < 3; i++) {
        int s = ((int *)(self + 0x98))[i];
        if (s == 1) {
            Ref r;
            r.take((char **)(self + 0xa8));
            r.call(*(int *)(self + 0xb0));
            return;
        }
        all = s == 2 ? all : 0;
    }
    if (all) {
        Ref r;
        r.take((char **)(self + 0xa8));
        r.call(0);
    }
}
