extern void *vt_140fc6df8[];
extern char g_141872d48;
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_14010e1c0(S *s, unsigned int f)
{
    s->vt = vt_140fc6df8;
    g_141872d48 = 0;
    if (f & 1) sub_140175470(s, 0x30);
    return s;
}
