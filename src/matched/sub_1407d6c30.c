extern void *vt_1410ba848[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_1407d6c30(S *s, unsigned int f)
{
    s->vt = vt_1410ba848;
    if (f & 1) sub_140175470(s, 0x8);
    return s;
}
