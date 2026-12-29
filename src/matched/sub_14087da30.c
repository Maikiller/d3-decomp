struct T { char d[0x58]; };
extern "C" void sub_14087d8c0(T *);
extern "C" void sub_14087da30(char *self)
{
    for (unsigned i = 0; i < *(unsigned *)(self + 0x14) / sizeof(T); ++i)
        sub_14087d8c0(*(T **)(self + 0x8) + i);
}
