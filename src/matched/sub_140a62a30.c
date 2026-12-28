extern void *vt_141159500[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_140a62a30(S *s, unsigned int f)
{
    s->vt = vt_141159500;
    if (f & 1) sub_140175470(s, 0x8);
    return s;
}
