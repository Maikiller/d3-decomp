extern "C" {
int sub_14019cd20(void *);
char *sub_140197c40(void *);
int sub_140701fe0(int);
void *sub_14017dce0(void *);
void sub_140297c40(void *, void *, void *, int, int, int);
void sub_14017db80(void *);
void sub_1402971c0(void *);
extern char g_14166ee98;
}
struct sub_140701160 {
    __int64 fields[3];
    sub_140701160(int id, const char *key);
    ~sub_140701160() { sub_14017db80(this); }
};
void sub_1402bc650(void *p) {
    if (!sub_14019cd20(p)) return;
    if (!(sub_140197c40(p)[0xc58] & 1)) {
        sub_140701160 text(sub_140701fe0(0x2e9), "InGameTrade_OtherPlayer_Busy");
        sub_140297c40(&g_14166ee98, p, sub_14017dce0(&text), 0, 0, 1);
    } else {
        sub_1402971c0(&g_14166ee98);
    }
}
