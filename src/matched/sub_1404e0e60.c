extern char *g_1416f5250;
extern char *sub_140175460(__int64);
void sub_1404e0e60(void) {
    char *p = g_1416f5250;
    *(char * *)(p + 0xb80) = sub_140175460(8);
    *(int *)*(char * *)(p + 0xb80) = -1;
    *(int *)(*(char * *)(p + 0xb80) + 0x4) = 0;
}
