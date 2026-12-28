extern void *vt_14106bf10[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_1405d3750(S *s, unsigned int f)
{
    s->vt = vt_14106bf10;
    if (f & 1) sub_140175470(s, 0x10);
    return s;
}
