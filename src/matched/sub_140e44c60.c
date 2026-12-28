extern void *vt_141204738[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_140e44c60(S *s, unsigned int f)
{
    s->vt = vt_141204738;
    if (f & 1) sub_140175470(s, 0x10);
    return s;
}
