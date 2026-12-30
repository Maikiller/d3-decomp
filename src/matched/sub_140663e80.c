void *sub_140175460(unsigned __int64);
void *sub_140663e80(void *ctx, int *values) {
    void *node = sub_140175460(0x28);
    *(void * *)((char *)node + 0x0) = 0;
    *(int *)((char *)node + 0x10) = 1;
    *(int *)((char *)node + 0x18) = values[0];
    *(int *)((char *)node + 0x1c) = values[1];
    *(int *)((char *)node + 0x20) = values[2];
    *(int *)((char *)node + 0x24) = values[3];
    return node;
}
