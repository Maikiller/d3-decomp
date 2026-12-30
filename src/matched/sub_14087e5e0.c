extern "C" {
    void sub_14087e620(void *, int);
    char *sub_14017dce0(void *);
    void sub_14017db80(void *);
    int sub_1406deb80(int, char *);
}
struct Temp {
    char data[0x20];
    Temp(int x) { sub_14087e620(this, x); }
    ~Temp() { sub_14017db80(this); }
};
extern "C" int sub_14087e5e0(int x) {
    Temp temp(x);
    return sub_1406deb80(0x2a, sub_14017dce0(&temp));
}
