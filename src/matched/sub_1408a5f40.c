extern void *g_1416f64d8;
void sub_1404e4dd0(void);
void sub_1401756f0(void *, int);
void sub_1408a5f40(void) {
    if (g_1416f64d8) {
        sub_1404e4dd0();
        sub_1401756f0(g_1416f64d8, 0);
        g_1416f64d8 = 0;
    }
}
