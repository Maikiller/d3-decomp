extern void *vt_1410df4a0[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_1408bffc0(S *s, unsigned int f)
{
    s->vt = vt_1410df4a0;
    if (f & 1) sub_140175470(s, 0x18);
    return s;
}
