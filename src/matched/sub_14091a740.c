#include <string.h>
typedef unsigned __int64 Size;
extern "C" void *sub_140175460(Size);
struct String {
    char *data;
    Size length, capacity;
    char local[0x10];
    void sub_14017b950(const char *, Size);
    __forceinline void assign(const char *s) { Size n = 0; if (*s) n = strlen(s); sub_14017b950(s, n); }
    String() {
        length = 0;
        data = local;
        capacity = (capacity & 0x800000000000000f) | 0xf;
        capacity |= 0x8000000000000000;
        data[0] = 0;
    }
    void *operator new(Size) { return sub_140175460(0x28); }
    void operator delete(void *);
};
extern "C" String *g_14180aec8;
extern "C" const char *g_14140dc80;
struct Msg {
    char pad[0x10]; unsigned bits; char pad2[4]; int a, b; String *name; int c;
    __forceinline String *mutable_name() { if (name == g_14180aec8) name = new String; return name; }
    __forceinline void set_name(const char *s) { bits |= 0xf; mutable_name()->assign(s); }
};
extern "C" void sub_14091a740(Msg *p) {
    p->a = 3;
    p->b = 14;
    p->c = 2;
    p->set_name(g_14140dc80);
}
