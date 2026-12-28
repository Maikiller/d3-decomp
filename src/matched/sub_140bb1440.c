extern void *vt_141175f68[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_140bb1440(S *s, unsigned int f)
{
    s->vt = vt_141175f68;
    if (f & 1) sub_140175470(s, 0x10);
    return s;
}
