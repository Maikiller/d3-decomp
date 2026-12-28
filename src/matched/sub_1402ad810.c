extern void *sub_140175460(unsigned __int64);

void *sub_1402ad810(void *ctx, void *src) {
    void *p = sub_140175460(0x2c);
   *(void **)p = 0;
    *(int *)((char *)p + 0x10) = 1;
    *(void * *)((char *)p + 0x18) = *(void **)src;
    *(int *)((char *)p + 0x20) = *(int *)((char *)src + 0x8);
    *(int *)((char *)p + 0x24) = *(int *)((char *)src + 0xc);
    *(int *)((char *)p + 0x28) = *(int *)((char *)src + 0x10);
    return p;
}
