extern "C" void sub_140c49760(void *, int, int);
extern "C" void sub_140c49a90(void *);
extern "C" void sub_140c497a0(void *, int);
extern "C" void sub_140c4a0d0(char *p, void *q)
{
    if (p && *(void **)(p + 0xe8))
        sub_140c49760(p, 0x3, 0x2);
    sub_140c49a90(q);
    if (p && *(void **)(p + 0xe8))
        sub_140c497a0(p, 0x3);
}
