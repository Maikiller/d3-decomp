extern void *vt_141125308[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_14091b400(S *s, unsigned int f)
{
    s->vt = vt_141125308;
    if (f & 1) sub_140175470(s, 0x8);
    return s;
}
