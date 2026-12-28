extern void *vt_1411424f0[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_1409f46d0(S *s, unsigned int f)
{
    s->vt = vt_1411424f0;
    if (f & 1) sub_140175470(s, 0x8);
    return s;
}
