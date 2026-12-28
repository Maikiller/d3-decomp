extern void *vt_14115f720[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_140aae3f0(S *s, unsigned int f)
{
    s->vt = vt_14115f720;
    if (f & 1) sub_140175470(s, 0x8);
    return s;
}
