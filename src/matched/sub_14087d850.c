struct T { char d[0x58]; };
extern "C" void sub_14087d8c0(T *);
extern "C" void sub_14087d850(char *self)
{
    for (unsigned i = 0; i < *(unsigned *)(self + 0x24) / sizeof(T); ++i)
        sub_14087d8c0(*(T **)(self + 0x18) + i);
}
