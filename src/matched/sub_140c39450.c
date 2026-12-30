extern char g_140fd78cc;
void *sub_140c54420(void *, char *);
int sub_140c39450(char *p) {
    if (*(void **)(p + 0x40)) return 0;
    *(void **)(p + 0x40) = sub_140c54420(*(void **)(p + 0x18), &g_140fd78cc);
    return *(void **)(p + 0x40) ? 0 : -1;
}
