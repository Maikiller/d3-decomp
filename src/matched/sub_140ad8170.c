#include <string.h>
extern "C" void sub_14017b820(void *, const char *, size_t);
extern "C" char g_141162e8c[];
extern "C" char g_14107b67c[];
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
struct X { Str sub_140ad8170(int, int, int, bool); };
Str X::sub_140ad8170(int, int, int, bool flag) {
    Str r(flag ? g_141162e8c : g_14107b67c);
    return r;
}
