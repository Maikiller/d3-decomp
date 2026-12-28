extern void *vt_140fe5c18[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_1401bc6e0(S *s, unsigned int f)
{
    s->vt = vt_140fe5c18;
    if (f & 1) sub_140175470(s, 0x10);
    return s;
}
