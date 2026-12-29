struct sub_14017db80 {
    char data[0x20];
    ~sub_14017db80();
};
struct sub_14017db00 : sub_14017db80 {
    sub_14017db00();
    void *sub_14017de10(const char *, ...);
};
typedef void (*Method)(void *, int);
struct sub_1401ba5a0 {
    char data[0x210];
    sub_1401ba5a0(void *, void *);
    Method **sub_1401983c0();
};
extern char g_1414c9d20;
void sub_1403f93d0() {
    for (int i = 0; i < 6; ++i) {
        sub_1401ba5a0 item(&g_1414c9d20, sub_14017db00().sub_14017de10(".ingredient_%d", i));
        Method **value = item.sub_1401983c0();
        (*value)[9](value, 0);
    }
}
