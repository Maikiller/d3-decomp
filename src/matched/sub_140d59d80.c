extern void (*g_140fc2240)(void *);

void sub_140d59d80(char *p) {
    if (*(void **)p) g_140fc2240(*(void **)p);
    *(void **)p = 0;
    *(void **)(p + 8) = 0;
    *(void **)(p + 0x10) = 0;
    *(int *)(p + 0x18) = 0;
    *(void **)(p + 0x28) = 0;
    *(void **)(p + 0x30) = 0;
}
