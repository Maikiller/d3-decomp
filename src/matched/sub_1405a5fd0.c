int sub_1405a5cb0(void);
extern int g_1413f7810[];
int sub_1405a5fd0(void) {
    int i = sub_1405a5cb0();
    if ((unsigned)i - 1 <= 0x15)
        return g_1413f7810[i];
    return -1;
}
