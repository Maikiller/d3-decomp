extern int g_14146def0, g_14146e1e0;
extern void sub_1401847c0(void *, int);
void sub_140180270(void)
{
    if (!g_14146def0) {
        if (g_14146e1e0) {
            char buffer[0x320];
            sub_1401847c0(buffer, 7);
        }
        g_14146def0 = 1;
    }
}
