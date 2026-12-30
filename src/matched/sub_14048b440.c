extern char * g_1416c5f00;
void sub_1405c9df0(char *, int), sub_1405cf340(char *, int);
void sub_14048b440(int i) {
    if (g_1416c5f00) {
        sub_1405c9df0(g_1416c5f00, i);
        sub_1405cf340(g_1416c5f00 + 0x2a0, i);
    }
}
