extern "C" {
void sub_1401204a0(void *);
void sub_1401204b0(void *);
int sub_1401c9df0(void);
int sub_140113ee0(void);
int sub_1401c9cf0(void);
void sub_14025d060(void);
void sub_1402545c0(void *, int, int, void *, void *, int, void (*)(void), int, int, int, int, int);
}
struct Lock {
    void *p;
    Lock(void *q) : p(q) { sub_1401204a0(q); }
    ~Lock() { sub_1401204b0(p); }
};
void sub_1402540c0(char *p, int id) {
    Lock lock(p);
    int flag = sub_1401c9df0() && !sub_140113ee0() && sub_1401c9cf0() ? 1 : 0;
    sub_1402545c0(p, 1, 0x2f, p + 0x1c8, p + 0x548, id, sub_14025d060, 0x8, flag, -1, 0, 1);
}
