extern "C" { void *sub_1409301c0(); void *sub_14094cd20(); void *sub_14094cd50(); }
extern "C" void sub_140f01c10(char *self)
{
    *(void **)(self + 0x18) = sub_1409301c0();
    *(void **)(self + 0x28) = sub_14094cd20();
    *(void **)(self + 0x30) = sub_14094cd50();
}
