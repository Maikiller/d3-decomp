extern int *sub_1401c4cc0(void);
extern void sub_1404a33f0(int, void *, int, int *);
extern int g_1413ef81c;
void sub_14036f1b0(void *p, void *unused) {
    unsigned __int64 arg;
    int *value = sub_1401c4cc0();
    sub_1404a33f0(0x1d5, &arg, 0x8, value);
    g_1413ef81c = *value;
}
