typedef void (*Method)(void *, int);
extern Method **g_1416cf110;
void sub_14057cc60(void)
{
    if (g_1416cf110) {
        (**g_1416cf110)(g_1416cf110, 5);
        g_1416cf110 = 0;
    }
}
