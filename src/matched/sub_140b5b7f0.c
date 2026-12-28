extern void *vt_14116e038[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_140b5b7f0(S *s, unsigned int f)
{
    s->vt = vt_14116e038;
    if (f & 1) sub_140175470(s, 0x8);
    return s;
}
