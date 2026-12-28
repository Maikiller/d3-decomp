typedef struct { char p[0x10]; char *end; char *cur; } Rd;
extern void sub_14018a0d0(Rd *, unsigned, __int64);
extern void sub_140171830(int, const char *, int, int);
__declspec(noreturn) extern void sub_140176250(int);
extern const char g_140fc6ead[];
int sub_1406f9040(void *a, unsigned short *v, char *t, Rd *r)
{
    __int64 n = *(short *)(t + 0x4c);
    int x;
    if (r->cur + n > r->end) return 0;
    x = *v;
    if (t[0x30] & 0x10) {
        if (x < *(int *)(t + 0x20) || x > *(int *)(t + 0x28)) {
            sub_140171830(0, g_140fc6ead, 0x8cc, 1);
            sub_140176250(1);
        }
        x -= *(int *)(t + 0x20);
    }
    sub_14018a0d0(r, x, n);
    return 1;
}
