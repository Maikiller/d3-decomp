void *sub_1405db520(void);
char *sub_140116000(void *);

void sub_1406cd1a0(void) {
    char *p = sub_140116000(sub_1405db520());
    if (*(int *)(p + 0x40) == 2)
        (*(void (**)(void *, int))(*(char **)p + 0x2e8))(p, 0);
}
