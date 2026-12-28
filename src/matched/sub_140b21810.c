extern void *vt_14116a658[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_140b21810(S *s, unsigned int f)
{
    s->vt = vt_14116a658;
    if (f & 1) sub_140175470(s, 0x8);
    return s;
}
