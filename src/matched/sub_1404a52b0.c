extern char *g_1416f5250;
unsigned sub_14076e730(void *, unsigned);

int sub_1404a52b0(void *self) {
    unsigned value = sub_14076e730(self, 0xfffff46f);
    char *p = g_1416f5250;
    return value && *(unsigned *)(p + 0x54) < value;
}
