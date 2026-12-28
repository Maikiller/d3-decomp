extern void *qword_1413e02c0;
extern void sub_1407339c0(void *o, void *p);
extern void *sub_140733a40(void *c, void *h, int a, const char *f, int line, __int64 x);
extern void sub_1408cdfd0(void *p, int n);
extern const char byte_141099610[];

typedef struct { void *p0; void *p8; char h10[4]; int f14; char h18[4]; int f1c; } B;

void sub_1407331d0(void *a, B *b, void *c, __int64 *d)
{
    sub_1407339c0(qword_1413e02c0, b->h18);
    sub_1407339c0(qword_1413e02c0, b->h10);
    if (b->f1c == 0) {
        b->p8 = 0;
    } else {
        b->p8 = sub_140733a40(c, b->h18, 4, byte_141099610, 0xf8f, *d);
        sub_1408cdfd0(b->p8, b->f1c);
    }
    if (b->f14 == 0)
        b->p0 = 0;
    else
        b->p0 = sub_140733a40(c, b->h10, 4, byte_141099610, 0xf9a, *d);
}
