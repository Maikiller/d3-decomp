extern void sub_1401204a0(void *);
extern void sub_1401204b0(void *);
extern void sub_14025cb50();
extern void sub_140257ef0(void *, int, int, void *, void *, int, void (*)(), int, int, int, int);
struct Guard {
    void *p;
    Guard(void *arg) : p(arg) { sub_1401204a0(p); }
    ~Guard() { sub_1401204b0(p); }
};
void sub_140257a00(char *p, int x) {
    if (*(int *)(p + 0x960)) {
        Guard lock(p);
        sub_140257ef0(p, 1, 0x21, p + 0x1c8, p + 0x548, x, sub_14025cb50, 8, 0, -1, 0);
    }
}
