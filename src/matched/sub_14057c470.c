extern void *vt_141064d58[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_14057c470(S *s, unsigned int f)
{
    s->vt = vt_141064d58;
    if (f & 1) sub_140175470(s, 0x8);
    return s;
}
