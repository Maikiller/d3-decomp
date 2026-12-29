extern char *g_141470d80;
extern void sub_1401a8630(int);
extern void sub_1401a7510(void *);
extern void sub_140174030(void *, void *);
extern void sub_140173530(void *);
extern void sub_1401203f0(void *);

void sub_1401a7c50(void) {
    sub_1401a8630(1);
    if (*(void **)(g_141470d80 + 0x44d0)) {
        sub_1401a7510(g_141470d80 + 0x44d0);
        *(void **)(g_141470d80 + 0x44d0) = 0;
    }
    char *p = g_141470d80;
    while (*(int *)(p + 0x4540)) {
        char *head = *(char **)(p + 0x4530);
        char *next = *(char **)(head + 0x10);
        *(char **)(p + 0x4530) = next;
        if (!next) *(void **)(p + 0x4538) = 0;
        else *(void **)(next + 8) = 0;
        --*(int *)(p + 0x4540);
        sub_140174030(*(void **)(p + 0x4548), head);
    }
    *(void **)(p + 0x4548) = 0;
    sub_140173530(p + 0x4550);
    sub_1401203f0(g_141470d80 + 0x45b0);
}
