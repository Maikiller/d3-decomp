extern "C" void *sub_1409301f0(void);
extern "C" void *sub_140961c70(void);
extern "C" void *sub_1409301c0(void);
extern "C" void sub_1409644a0(char *p)
{
    *(void **)(p + 0x18) = sub_1409301f0();
    *(void **)(p + 0x20) = sub_140961c70();
    *(void **)(p + 0x28) = sub_1409301c0();
}
