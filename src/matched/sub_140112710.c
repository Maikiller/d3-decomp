extern void (*imp_140fc18e0)(unsigned int);
unsigned int sub_1401124f0(void *);
void sub_140113230(void *, unsigned int);
typedef struct { void *a; unsigned long long b; } S;
void sub_140112710(S *s)
{
    imp_140fc18e0(sub_1401124f0(s));
    sub_140113230(s, 0xffffffff);
    s->b = 0;
}
