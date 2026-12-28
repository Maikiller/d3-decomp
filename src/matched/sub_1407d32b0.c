struct P { int x, y; };
struct S { char pad[0xa0]; P c; char pad2[8]; void *b0; };
extern "C" void sub_14072eea0(void *, P *, int);
#pragma code_seg(".x")
static __forceinline bool eq(const P &a, const P &b) { return ((a.x - b.x) | (a.y - b.y)) == 0; }
#pragma code_seg()
extern "C" void sub_1407d32b0(S *s, P *p, int v)
{
    if (s->c.x != -1 && s->c.y != -1 && eq(*p, s->c)) s->c.y = v;
    if (s->b0) sub_14072eea0(s->b0, p, v);
}
