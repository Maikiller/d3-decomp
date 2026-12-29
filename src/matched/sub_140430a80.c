extern char *sub_140175460(unsigned __int64);

void *sub_140430a80(void *owner, char *value) {
    char *p = sub_140175460(0x28);
    *(void **)p = 0;
    *(int *)(p + 0x10) = 1;
    *(void **)(p + 0x18) = *(void **)value;
    *(unsigned short *)(p + 0x20) = *(unsigned short *)(value + 8);
    return p;
}
