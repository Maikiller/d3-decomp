extern void *vt_14117a8b0[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_140bcc630(S *s, unsigned int f)
{
    s->vt = vt_14117a8b0;
    if (f & 1) sub_140175470(s, 0x8);
    return s;
}
