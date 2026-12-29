char *sub_1401c97f0(void);
void sub_1404f0d90(void *);

void sub_1404f1020(void) {
    char *p = sub_1401c97f0();
    if (p) {
        sub_1404f0d90(p + 0x30);
        sub_1404f0d90(p + 0x68);
    }
}
