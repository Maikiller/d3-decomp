extern void *vt_141143220[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_1409fc6f0(S *s, unsigned int f)
{
    s->vt = vt_141143220;
    if (f & 1) sub_140175470(s, 0x8);
    return s;
}
