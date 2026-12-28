extern "C" void sub_140c158d0(void *);
extern "C" void sub_140bf2d00(char *self)
{
    sub_140c158d0(*(void **)self);
    *(char *)(self + 0x8) = 1;
}
