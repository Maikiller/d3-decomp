extern char *g_141470d80;
extern void sub_1401a9a80(int);
extern void sub_1401a7510(void *);
extern void sub_140174030(void *, void *);
extern void sub_140173530(void *);
extern void sub_1401203f0(void *);

void sub_1401a9850(void) {
    sub_1401a9a80(1);
    if (*(void **)(g_141470d80 + 0x44c8)) {
        sub_1401a7510(g_141470d80 + 0x44c8);
        *(void **)(g_141470d80 + 0x44c8) = 0;
    }
    char *p = g_141470d80;
    while (*(int *)(p + 0x44e8)) {
        char *head = *(char **)(p + 0x44d8);
        char *next = *(char **)(head + 0x10);
        *(char **)(p + 0x44d8) = next;
        if (!next) *(void **)(p + 0x44e0) = 0;
        else *(void **)(next + 8) = 0;
        --*(int *)(p + 0x44e8);
        sub_140174030(*(void **)(p + 0x44f0), head);
    }
    *(void **)(p + 0x44f0) = 0;
    sub_140173530(p + 0x44f8);
    sub_1401203f0(g_141470d80 + 0x4588);
}
