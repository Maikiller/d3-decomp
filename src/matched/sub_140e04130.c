extern void *vt_1411ffa60[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_140e04130(S *s, unsigned int f)
{
    s->vt = vt_1411ffa60;
    if (f & 1) sub_140175470(s, 0x10);
    return s;
}
