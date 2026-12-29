#include <string.h>
typedef unsigned __int64 Size;
extern "C" void sub_140175be0(void *);
struct String {
    char *data;
    Size length, capacity;
    char local[0x10];
    void sub_140176e10(Size);
    __forceinline String(const char *s, Size n) {
        length = 0;
        data = local;
        capacity = (capacity & 0x800000000000000f) | 0xf;
        capacity |= 0x8000000000000000;
        data[0] = 0;
        sub_140176e10(n);
        memcpy(data, s, n);
        data[n] = 0;
        length = n;
    }
    __forceinline ~String() { if (!(capacity & 0x8000000000000000)) sub_140175be0(data); }
};
extern "C" int sub_140ab6540(void *, const String &, int);
extern "C" int sub_140ab6220(void *key)
{
    return sub_140ab6540(key, String("CurrentMajorVersionNumber", strlen("CurrentMajorVersionNumber")), 0);
}
