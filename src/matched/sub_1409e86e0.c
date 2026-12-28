extern void sub_1409e8360(void *);
extern void sub_1409e8810(void);
void sub_1409e86e0(char *p) {
    if (*(unsigned *)(p + 0x5c) < 0x100)
        sub_1409e8360(p);
    sub_1409e8810();
}
