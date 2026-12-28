extern "C" void sub_14033da90(void *, void *);
struct It { void *p; It() {} };
It sub_140344850(char *f, char *l, It d)
{
    for (; f != l; f += 24)
        sub_14033da90(d.p, f);
    return d;
}
