extern "C" void *sub_1407f2590();
extern "C" void *sub_1408bf970();
extern "C" void sub_1408be480(char *p) {
    *(void **)(p + 0x30) = sub_1407f2590();
    *(void **)(p + 0x38) = sub_1408bf970();
    *(void **)(p + 0x40) = sub_1407f2590();
}
