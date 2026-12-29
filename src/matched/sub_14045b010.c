extern "C" {
extern char *g_1416c5c78, g_141055178[];
int sub_1406e9df0(void);
char *sub_14036fb10(void);
int sub_140345030(void *, int);
int sub_140326f50(void);
int sub_14052b4f0(char *, int);
void sub_1405386c0(char *, int, int);
void sub_14017db80(void *);
}
struct Text {
    char storage[0x18];
    ~Text() { sub_14017db80(this); }
};
extern "C" Text sub_14017dac0(const char *);
struct sub_14017da80 {
    char storage[0x18];
    sub_14017da80(const Text &);
    ~sub_14017da80();
};
struct Payload {
    sub_14017da80 text;
    bool flag;
    Payload(const Text &s) : text(s), flag(true) {}
    ~Payload();
    Payload(const Payload &);
};
extern "C" void sub_1402a5840(Payload);
extern "C" void sub_14045b010(void *unused)
{
    if (!g_1416c5c78) return;
    if (!sub_1406e9df0()) {
        char *obj = *(char **)(sub_14036fb10() + 0x20);
        if (*(void **)(obj + 0x130) && !sub_140345030(*(void **)(obj + 0x130), 1)) {
            sub_1402a5840(sub_14017dac0(g_141055178));
            return;
        }
    }
    int id = sub_140326f50();
    int value = sub_14052b4f0(g_1416c5c78 + 0xf0, id);
    sub_1405386c0(g_1416c5c78 + 0xf0, value, 0);
}
