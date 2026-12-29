extern "C" void sub_140c49760(void *, int, int);
extern "C" void sub_140c4afe0(void *);
extern "C" void sub_140c497a0(void *, int);
extern "C" void sub_140c4ab50(char *p, void *q)
{
    if (p && *(void **)(p + 0xe8))
        sub_140c49760(p, 0x3, 0x2);
    sub_140c4afe0(q);
    if (p && *(void **)(p + 0xe8))
        sub_140c497a0(p, 0x3);
}
