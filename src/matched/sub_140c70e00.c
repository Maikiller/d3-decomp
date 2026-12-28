extern void *vt_141193e60[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_140c70e00(S *s, unsigned int f)
{
    s->vt = vt_141193e60;
    if (f & 1) sub_140175470(s, 0x18);
    return s;
}
