extern void *vt_140fc7078[];
extern void (*imp_140fc1e18)(void *);
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; unsigned long long d[2]; } S;
S *sub_14010e560(S *s, unsigned int f)
{
    s->vt = vt_140fc7078;
    imp_140fc1e18(s->d);
    if (f & 1) sub_140175470(s, 0x18);
    return s;
}
