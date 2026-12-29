extern "C" void sub_140175be0(void *);
extern "C" void sub_140175470(void *, unsigned __int64);
struct Str {
    char *data;
    unsigned __int64 size;
    __int64 capacity;
    __int64 local[2];
    ~Str() { if (capacity >= 0) sub_140175be0(data); }
    static void operator delete(void *p, unsigned __int64 n) { sub_140175470(p, n); }
};
extern "C" Str *g_14180aec8;
#define KILL(off) { Str *s = *(Str **)(p + off); if (s != g_14180aec8) delete s; }
extern "C" void sub_140a4e090(char *p)
{
    KILL(0x38)
    KILL(0x40)
    KILL(0x48)
    KILL(0x50)
    KILL(0x68)
}
