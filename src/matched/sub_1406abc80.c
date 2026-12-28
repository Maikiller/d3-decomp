extern "C" void sub_1406b6640(void *, void *);
struct It { void *p; It() {} };
It sub_1406abc80(char *f, char *l, It d)
{
    for (; f != l; f += 40)
        sub_1406b6640(d.p, f);
    return d;
}
