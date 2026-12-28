extern "C" void sub_140c15900(void *);
extern "C" void sub_140bf3b80(char *self)
{
    sub_140c15900(*(void **)self);
    *(char *)(self + 0x8) = 0;
}
