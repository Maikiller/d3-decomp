extern char *g_1416c60d0;
extern int sub_1406ee4e0(void);
void sub_1404bc6d0(void)
{
    char *p = g_1416c60d0;
    if (*(int *)(p + 0x1b80) == 1) {
        *(int *)(p + 0x1b80) = 2;
        *(int *)(p + 0x1b90) = sub_1406ee4e0() + 0xb4;
    }
}
