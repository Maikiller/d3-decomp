extern void sub_1402a0ac0(void *, void *, void *);
extern void sub_1402a1400(void *, void *, void *);

void sub_1402a0940(void *first, void *last, void *out)
{
    sub_1402a0ac0(first, last, out);
    sub_1402a1400(first, last, out);
}
