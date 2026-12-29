extern __int64 *g_14166f018;
extern void sub_140455780(void);
extern void sub_1404484d0(void);
extern void sub_1404534a0(void);
extern void sub_14045fe90(void);

void sub_140327c20(void) {
    if (g_14166f018) {
        sub_140455780();
        sub_1404484d0();
        sub_1404534a0();
        sub_14045fe90();
        *g_14166f018 = -1;
    }
}
