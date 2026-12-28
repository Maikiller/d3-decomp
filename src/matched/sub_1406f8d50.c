typedef struct { char p[0x10]; char *end; char *cur; } Rd;
extern void sub_14018a380(Rd *, unsigned __int64, __int64);
extern void sub_140171830(int, const char *, int, int);
__declspec(noreturn) extern void sub_140176250(int);
extern const char g_140fc6ead[];
int sub_1406f8d50(void *a, __int64 *v, char *t, Rd *r)
{
    __int64 n = *(short *)(t + 0x4c);
    __int64 x;
    if (r->cur + n > r->end) return 0;
    x = *v;
    if (t[0x30] & 0x10) {
        if (x < *(__int64 *)(t + 0x20) || x > *(__int64 *)(t + 0x28)) {
            sub_140171830(0, g_140fc6ead, 0x72b, 1);
            sub_140176250(1);
        }
        x -= *(__int64 *)(t + 0x20);
    }
    sub_14018a380(r, x, n);
    return 1;
}
