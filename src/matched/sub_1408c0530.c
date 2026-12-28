typedef struct { char pad[0x18]; int lo, hi; unsigned int bits; } A;
typedef struct { char pad[0x10]; unsigned __int64 cap, pos; } B;
extern void sub_14018a0d0(B *b, int v, unsigned int bits);
extern void sub_140171830(int a, const char *s, int line, int b);
__declspec(noreturn) extern void sub_140176250(int a);
extern const char byte_140fc6ead[];

static __forceinline int fits(B *b, unsigned __int64 n) { return n + b->pos <= b->cap; }

int sub_1408c0530(A *a, B *b, char *c)
{
    int v;
    if (!fits(b, a->bits))
        return 0;
    v = *(int *)(c + 0xc);
    if (v < a->lo || v > a->hi) {
        sub_140171830(0, byte_140fc6ead, 0xe0, 1);
        sub_140176250(1);
    }
    sub_14018a0d0(b, v - a->lo, a->bits);
    return 1;
}
