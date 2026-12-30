extern int g_14166ef70;
void sub_1402e4610(char *, void *);
void sub_1402e4ba0(char *);
void sub_1402e3d90(char *p, int x, void *arg) {
    char *q = *(void **)(p + 0x0);
    if (*(int *)(p + 0x8) != g_14166ef70) return;
    --*(int *)(q + 0x30);
    *(int *)(q + 0x8) = x;
    if (!x) sub_1402e4610(q + 0x10, arg);
    sub_1402e4ba0(q);
}
