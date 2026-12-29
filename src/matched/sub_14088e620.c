extern "C" { void *sub_1408b1ca0(); void *sub_14089a6d0(); void *sub_1408aa170(); }
extern "C" void sub_14088e620(char *self)
{
    *(void **)(self + 0x18) = sub_1408b1ca0();
    *(void **)(self + 0x28) = sub_14089a6d0();
    *(void **)(self + 0x68) = sub_1408aa170();
}
