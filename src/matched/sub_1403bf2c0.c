extern char *g_1416f5250; extern int g_1413efe10, g_1413efe14;
char *sub_1401ba830(void *, int); void sub_1403b5690(void);
void sub_1403bf2c0(char *a, int b)
{
    if (b != -1) {
        void *m = *(void **)(g_1416f5250 + 0xa20);
        char *p;
        if (m) {
            p = sub_1401ba830(m, b == g_1413efe10 ? g_1413efe14 : b);
            if (p) {
                *(int *)(a + 0xb38) = b;
                *(int *)(p + 0x248) |= 1;
                sub_1403b5690();
            }
        }
    }
}
