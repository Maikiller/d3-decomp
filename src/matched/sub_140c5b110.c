extern void (*g_141414840)(void *);
void sub_140c34aa0(void *);

int sub_140c5b110(char *self) {
    char *p = *(char **)(self + 0x1a8);
    g_141414840(*(void **)p);
    *(void **)p = 0;
    sub_140c34aa0(p + 0x28);
    return 0;
}
