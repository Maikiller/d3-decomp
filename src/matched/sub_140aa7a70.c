extern void *vt_14115ee58[];
void sub_140175470(void *, unsigned long long);
typedef struct { void **vt; } S;
S *sub_140aa7a70(S *s, unsigned int f)
{
    s->vt = vt_14115ee58;
    if (f & 1) sub_140175470(s, 0x10);
    return s;
}
