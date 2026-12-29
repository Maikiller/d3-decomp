struct Msg;
void sub_140b74c40(Msg *, const char *, int);
void sub_140b75180(Msg *, const char *);
void sub_140b74ee0(Msg *);
extern "C" void sub_140b751f0(void *);
extern "C" char g_140fc6ead[];
struct Core {
    __int64 a;
    const char *format;
    char *buffer;
    unsigned __int64 capacity;
    __int64 length;
    int level;
    const char *name;
    char storage[0x200];
    Core(const char *f, int l, const char *n) {
        a = 0;
        format = f;
        buffer = storage;
        capacity = 0x200;
        length = 0;
        level = l;
        name = n;
    }
    ~Core() { sub_140b751f0(this); }
};
struct Msg : Core {
    Msg(const char *f, int l, const char *n, const char *tag) : Core(f, l, n) { sub_140b74c40(this, tag, 0); }
    ~Msg() { sub_140b74ee0(this); }
};

extern "C" void sub_140b58070(const char **arg)
{
    Msg m("shmem get data failure '%s'", 0x4, "BNL_Scene", g_140fc6ead);
    sub_140b75180(&m, *arg);
}
