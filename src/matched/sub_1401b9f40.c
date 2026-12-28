extern void sub_1401b1480(void *);
extern void sub_14072f1d0(void *);
typedef struct { char p[0x210]; char a[8]; char b[0x18]; int n; } S;
void sub_1401b9f40(void *u, S *s)
{
    if (s->n) { sub_1401b1480(s->b); s->n = 0; }
    sub_14072f1d0(s->a);
}
