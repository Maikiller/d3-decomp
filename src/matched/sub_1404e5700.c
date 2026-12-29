extern char *g_1416c6410;
void sub_1408a65f0(void *, void *);
void sub_1404e5700(char *p) {
    sub_1408a65f0(*(void **)(g_1416c6410 + 0xe0), p);
    *(void **)(p + 0x28) = 0;
    *(void **)(p + 0x30) = 0;
    *(void **)(p + 0x38) = 0;
}
