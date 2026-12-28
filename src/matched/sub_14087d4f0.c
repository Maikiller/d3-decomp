extern "C" void sub_140175490(void *, int);
extern "C" void sub_14087d530(void *);
extern "C" void sub_14087d4f0(void *a, char *o)
{
    sub_140175490(o, 0x1060);
    o += 0x20;
    for (int i = 0; i < 100; i++, o += 0x28) sub_14087d530(o);
}
