extern char *g_1416f5250;
extern void sub_1404c1ba0(void *);
void sub_1404c0540(void *arg) {
    sub_1404c1ba0(arg);
    char *p = *(char * *)(g_1416f5250 + 0xaa8);
    *(int *)(p + 0x400) = 0;
    *(__int64 *)(p + 0x488) = -1;
    *(int *)(p + 0x498) = 0;
}
