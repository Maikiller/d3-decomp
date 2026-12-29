typedef unsigned __int64 u64;
extern "C" void sub_140175be0(void *);
extern "C" void sub_140175470(void *, u64);
struct Str { void *data; __int64 size, cap; };
extern "C" Str *g_14180aec8;
extern "C" void *g_141871e08;
struct Msg { virtual ~Msg(); };
extern "C" void sub_140eed580(char *p)
{
    Str *s = *(Str **)(p + 0x30);
    if (s != g_14180aec8 && s) {
        if (s->cap >= 0)
            sub_140175be0(s->data);
        sub_140175470(s, 0x28);
    }
    if (p != g_141871e08) {
        delete *(Msg **)(p + 0x18);
        delete *(Msg **)(p + 0x20);
        delete *(Msg **)(p + 0x38);
        delete *(Msg **)(p + 0x40);
        delete *(Msg **)(p + 0x48);
    }
}
