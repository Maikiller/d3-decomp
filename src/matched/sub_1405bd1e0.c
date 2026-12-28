extern void *vt_14106aba0[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_1405bd1e0(S *s, unsigned int f)
{
    s->vt = vt_14106aba0;
    if (f & 1) sub_140175470(s, 0x8);
    return s;
}
