extern "C" void sub_140537f90(void *, void *);
struct It { void *p; It() {} };
It sub_140665510(char *f, char *l, It d)
{
    for (; f != l; f += 12)
        sub_140537f90(d.p, f);
    return d;
}
