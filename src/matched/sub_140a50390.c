#include <string.h>
struct Str;
extern "C" void sub_140176e10(Str *, unsigned __int64);
struct Str {
    char *p;
    unsigned __int64 n;
    unsigned __int64 cap : 63;
    unsigned __int64 owned : 1;
    char buf[0x10];
    __forceinline Str(const char *s, unsigned __int64 len)
    {
        n = 0;
        p = buf;
        cap = 0xf;
        owned = 1;
        buf[0] = 0;
        sub_140176e10(this, len);
        memcpy(p, s, len);
        p[len] = 0;
        n = len;
    }
    ~Str();
};
struct T { Str sub_140a50390(); };
Str T::sub_140a50390()
{
    return Str("Blizzard.Telemetry.Standard.Network.ConnectFail", 0x2f);
}
