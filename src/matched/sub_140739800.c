extern char *sub_14073a0c0(void *);
int *sub_140739800(void *p, int *out) {
    char *v = sub_14073a0c0(p);
    out[0] = *(int *)(v + 0x10);
    out[1] = *(int *)(v + 0x14);
    int z = *(int *)(v + 0x18);
    out[3] = *(int *)(v + 0x50);
    out[2] = z;
    return out;
}
