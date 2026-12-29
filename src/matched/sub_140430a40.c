extern char *sub_140175460(unsigned __int64);
char *sub_140430a40(void *ctx, char *src) {
    char *p = sub_140175460(0x28);
    *(void * *)(p + 0x0) = 0;
    *(int *)(p + 0x10) = 1;
    *(void * *)(p + 0x18) = *(void * *)(src + 0x0);
    *(unsigned char *)(p + 0x20) = *(unsigned char *)(src + 0x8);
    return p;
}
