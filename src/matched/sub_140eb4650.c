typedef struct N { float c[4]; char p[0x10]; struct N *ch[2]; } N;
extern void sub_140193bb0(void *, void *);
void sub_140eb4650(void *a, const float *s, N *n, void *out)
{
    float rr = s[3] + n->c[3];
    float dx = n->c[0] - s[0], dy = n->c[1] - s[1], dz = n->c[2] - s[2];
    unsigned __int64 i;
    N **ch;
    if (dy * dy + dx * dx + dz * dz > rr * rr) return;
    ch = n->ch;
    if (ch[1]) i = 2;
    else if (ch[0]) i = 1;
    else { sub_140193bb0(out, n); return; }
    do
        sub_140eb4650(a, s, *ch++, out);
    while (--i);
}
