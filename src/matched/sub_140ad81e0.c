#include <string.h>
extern "C" void sub_14017b820(void *, const char *, size_t);
extern "C" char g_141162e84[];
extern "C" char g_141162e88[];
struct Base { ~Base(); };
struct Str : Base {
    char d[0x20];
    Str(const char *s) {
        size_t n = 0;
        if (*s) n = strlen(s);
        sub_14017b820(this, s, n);
    }
    ~Str();
};
struct X { Str sub_140ad81e0(int, int, int, bool); };
Str X::sub_140ad81e0(int, int, int, bool flag) {
    Str r(flag ? g_141162e84 : g_141162e88);
    return r;
}
