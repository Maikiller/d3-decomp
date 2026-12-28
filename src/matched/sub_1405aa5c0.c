extern void *vt_141069f20[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_1405aa5c0(S *s, unsigned int f)
{
    s->vt = vt_141069f20;
    if (f & 1) sub_140175470(s, 0xb0);
    return s;
}
