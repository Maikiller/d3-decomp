extern "C" { void *sub_1408b1b50(); void *sub_1408b1df0(); void *sub_1408b1b80(); }
extern "C" void sub_1408ac620(char *self)
{
    *(void **)(self + 0x20) = sub_1408b1b50();
    *(void **)(self + 0x28) = sub_1408b1df0();
    *(void **)(self + 0x38) = sub_1408b1b80();
}
