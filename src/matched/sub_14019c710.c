typedef struct { __int64 q; char b[8]; } S;
char *F1(S *o);
void F2(char *d, __int64 a, void *b);
__int64 *F3(void);
__int64 *F4(void);
void *F5(__int64 *r);
typedef void (*VF)(void *);
void sub_14019c710(S *o)
{
    char *d = F1(o) + 0x10;
    if (d != (char *)o) F2(d, o->q, o->b);
    if (o->q == *F3()) {
        __int64 *r = F4();
        if (*r != *F3()) {
            void *x = F5(r);
            (*(VF **)x)[19](x);
        }
    }
}
