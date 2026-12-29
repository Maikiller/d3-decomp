extern char *g_1416f5250;
void sub_140175470(void *, int);

void sub_1404e0e30(void) {
    char *p = g_1416f5250;
    sub_140175470(*(void **)(p + 0xb80), 8);
    *(void **)(p + 0xb80) = 0;
}
