extern "C" void sub_14019cf90(void *, void *);
struct It { void *p; It() {} };
It sub_14030f0c0(char *f, char *l, It d)
{
    for (; f != l; f += 8)
        sub_14019cf90(d.p, f);
    return d;
}
