typedef unsigned __int64 u64;
extern "C" void sub_140b751f0(void *);
extern "C" char g_140fc6ead[];
struct Base {
    u64 a; const char *text; char *buf; u64 cap; u64 len; int level; const char *tag;
    char storage[0x200];
    Base(const char *t) : a(0), text(t), buf(storage), cap(0x200), len(0), level(2), tag("BNL_Browser") {}
    ~Base() { sub_140b751f0(this); }
};
struct Msg;
extern "C" void sub_140b74c40(Msg *, const char *, int);
extern "C" void sub_140b74ee0(Msg *);
struct Msg : Base { Msg(const char *t) : Base(t) { sub_140b74c40(this, g_140fc6ead, 0); } };
extern "C" void sub_140b47ad0(char *p) {
    void (*cb)(void *) = *(void (**)(void *))(p + 0x3c8);
    if (!cb) {
        Msg m("[OnPermissionsCleared] callback not assigned.");
        sub_140b74ee0(&m);
    } else {
        cb(p + 0x3d8);
    }
}
