extern char * g_14166ea48;

void sub_14028f860(void)
{
    for (int i = 0; i < *(int *)(g_14166ea48 + 0xb88); ++i) {
        char *p = g_14166ea48 + 0x840 + 40 * i;
        *(int *)p = -1;
        *(__int64 *)(p + 8) = 0;
        *(__int64 *)(p + 16) = 0;
        *(__int64 *)(p + 24) = 0;
        *(__int64 *)(p + 32) = 0;
    }
}
