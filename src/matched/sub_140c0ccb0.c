extern void *vt_141180dc8[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_140c0ccb0(S *s, unsigned int f)
{
    s->vt = vt_141180dc8;
    if (f & 1) sub_140175470(s, 0x8);
    return s;
}
