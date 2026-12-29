struct sub_1409353b0 { char d[0x20]; ~sub_1409353b0(); };
struct sub_140934650 : sub_1409353b0 { sub_140934650(void *); };
extern "C" void *sub_14010e1b0(void *);
extern "C" void *sub_140ed0fb0(void *, void *);
extern "C" void *sub_140dedad0(void *a, void *b, void *c)
{
    void *x = sub_14010e1b0(c);
    sub_140934650 s1(a);
    sub_140934650 s2(b);
    return sub_140ed0fb0(x, &s1);
}
