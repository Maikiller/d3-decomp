typedef unsigned __int64 u64;
extern "C" u64 strlen(const char *);
#pragma intrinsic(strlen)
extern "C" const char *sub_140b1c4f0(float, char *);
extern "C" void sub_14017b820(void *, const char *, u64);
struct Str { char d[0x20]; Str(const char *s, u64 n) { sub_14017b820(this, s, n); } ~Str(); };
Str sub_140b1cbd0(float v) {
    char buf[0x20];
    const char *s = sub_140b1c4f0(v, buf);
    return Str(s, *s ? strlen(s) : 0);
}
