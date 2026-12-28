unsigned int sub_14011fe70(void);
extern unsigned int g_141426370, g_14142639c;
typedef struct { char a, b; unsigned int t; } S;
unsigned int *sub_1404cd280(unsigned int *out, S *s)
{
    unsigned int now = sub_14011fe70();
    if (s->t && now - s->t > 1000) s->t = 0;
    if (s->t) *out = ((now - s->t) / 250) & 1 ? g_14142639c : g_141426370;
    else *out = (s->a && !s->b) ? g_141426370 : g_14142639c;
    return out;
}
