void sub_140175490(void *, int);
void sub_140175470(void *);
long sub_140120230(void *);
void sub_1402a40f0(void *);
typedef struct B { void *a; void (*fn)(void *); long rc; char pad[4]; char ctx[8]; } B;
typedef struct { char p[0x98]; char m[0x10]; B *b; } S;
void sub_1402a41b0(S *s)
{
    sub_140175490(s->m, 0xc);
    if (s->b) {
        if (sub_140120230(&s->b->rc) == 0) {
            B *b = s->b;
            b->fn(b->ctx);
            sub_140175470(b);
        }
        s->b = 0;
    }
    sub_1402a40f0(s);
}
