extern void *vt_14105a908[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_1404dd020(S *s, unsigned int f)
{
    s->vt = vt_14105a908;
    if (f & 1) sub_140175470(s, 0x8);
    return s;
}
