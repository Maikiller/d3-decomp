struct S { char pad[0x474]; float t; char p2[4]; int v; int started; char p3[0x14]; int on; };
extern void sub_1401e80c0(struct S *, float);
int sub_1401e8b80(struct S *s, int v, float t)
{
    if (!s->on) return 0;
    s->v = v;
    if (!s->started) {
        s->t = t;
        s->started = 1;
        sub_1401e80c0(s, 0.0f);
    }
    return 1;
}
