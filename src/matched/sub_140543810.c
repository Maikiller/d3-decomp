extern void **sub_1401ba3b0(void);
extern void sub_140543850(void *);
extern void sub_140543b90(void *);

void sub_140543810(char *p) {
    if (*(void **)(p + 0x98) != *sub_1401ba3b0()) {
        sub_140543850(p);
        sub_140543b90(p);
    }
}
