extern int sub_14037a160(int, void *, int, float, float, int, int);

int sub_14037ce10(char *p) {
    return sub_14037a160(*(int *)p, *(void **)(p + 8), *(int *)(p + 0x10),
                         *(float *)(p + 0x14), *(float *)(p + 0x18),
                         *(int *)(p + 0x1c), *(int *)(p + 0x20));
}
