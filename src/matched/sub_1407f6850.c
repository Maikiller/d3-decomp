extern void sub_140175490(void *, int);
typedef struct { char p[0xc]; int a; int b; char q[0x18]; __int64 x; __int64 y; __int64 z; } S;
void sub_1407f6850(void *u, S *s)
{
    sub_140175490(s, 0x48);
    s->a = -1;
    s->b = 0;
    *(__int64 *)((char *)s + 0x3c) = 0;
    *(__int64 *)((char *)s + 0x2c) = 0;
    *(__int64 *)((char *)s + 0x34) = 0;
}
