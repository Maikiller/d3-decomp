extern char *g_1416c5cd0;
int sub_1406ebd00(void);
void sub_14047b640(void) {
    if (g_1416c5cd0) {
        *(int *)(g_1416c5cd0 + 0xb0) = 1;
        *(int *)(g_1416c5cd0 + 0xb4) = sub_1406ebd00();
    }
}
