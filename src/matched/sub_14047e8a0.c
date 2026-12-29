extern "C" int sub_140120230(char *);
extern "C" void sub_140175470(char *);
extern "C" char *sub_14036fb10();

struct Ref {
    char *ptr;
    ~Ref() {
        if (ptr) {
            if (!sub_140120230(ptr + 0x10)) {
                char *block = ptr;
                (*(void (**)(char *))(block + 0x8))(block + 0x18);
                sub_140175470(block);
            }
            ptr = 0;
        }
    }
};
extern "C" Ref sub_1404787d0(void *const &);
struct Target {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void run(void *const &, const Ref &);
};

extern "C" void sub_14047e8a0(void *p)
{
    char *context = *(char **)(sub_14036fb10() + 0x20);
    Target *target = *(Target **)(context + 0x50);
    typedef void (*Dispatch)(Target *, void **, const Ref &);
    Dispatch dispatch = *(Dispatch *)(*(char **)target + 0xa8);
    void *copy = p;
    Ref ref = sub_1404787d0(copy);
    dispatch(target, &p, ref);
}
