extern "C" void *memcpy(void *, const void *, unsigned __int64);
void sub_140af8770(char *, unsigned);
void sub_140af8590(char *, unsigned __int64);
static __forceinline unsigned __int64 encode(double v) {
    union { double d; unsigned __int64 u; } x;
    x.d = v;
    return x.u;
}
void sub_140af9220(unsigned key, double value, char *out) {
    sub_140af8770(out, (key * 8) | 1);
    sub_140af8590(out, encode(value));
}
