extern void *sub_1409da530(void), *sub_1409da530(void), *sub_1409da320(void), *sub_1409da410(void);
void sub_1409cf6d0(char *p) {
    *(void **)(p + 0x20) = sub_1409da530();
    *(void **)(p + 0x28) = sub_1409da530();
    *(void **)(p + 0x30) = sub_1409da320();
    *(void **)(p + 0x38) = sub_1409da410();
}
