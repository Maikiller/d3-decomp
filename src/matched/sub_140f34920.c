extern "C" { void *sub_140f38e30(); void *sub_140f38d70(); void *sub_140f38e00(); }
extern "C" void sub_140f34920(char *self)
{
    *(void **)(self + 0x18) = sub_140f38e30();
    *(void **)(self + 0x28) = sub_140f38d70();
    *(void **)(self + 0x30) = sub_140f38e00();
}
