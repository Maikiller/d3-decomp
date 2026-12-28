typedef struct N { float c[4]; char p[0x10]; struct N *ch[2]; } N;
extern void sub_140193bb0(void *, void *);
void sub_140eb44f0(void *a, const float *s, N *n, void *out)
{
    float dx = s[0] - n->c[0], dy = s[1] - n->c[1], dz = s[2] - n->c[2];
    unsigned __int64 i;
    N **ch;
    if (dy * dy + dx * dx + dz * dz > n->c[3] * n->c[3]) return;
    ch = n->ch;
    if (ch[1]) i = 2;
    else if (ch[0]) i = 1;
    else { sub_140193bb0(out, n); return; }
    do
        sub_140eb44f0(a, s, *ch++, out);
    while (--i);
}
