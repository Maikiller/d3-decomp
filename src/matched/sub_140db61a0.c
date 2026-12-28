extern void (*g_140fc2538)(void *);

void sub_140db61a0(char *p) {
    g_140fc2538(*(void **)(p + 0x10));
    *(void **)(p + 0x10) = 0;
    *(int *)(p + 0x8) = 0;
    *(void **)p = 0;
}
