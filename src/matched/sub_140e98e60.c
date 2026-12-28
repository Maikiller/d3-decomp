extern void *vt_14120ad38[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_140e98e60(S *s, unsigned int f)
{
    s->vt = vt_14120ad38;
    if (f & 1) sub_140175470(s, 0x8);
    return s;
}
