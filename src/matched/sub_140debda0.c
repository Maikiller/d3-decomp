extern "C" {
extern char g_1411fe9e0[];
int sub_140170f40(int, int, int);
void sub_140170df0(int, int, int, char *, int, void *);
void sub_140175be0(void *);
}
struct Text {
    void *value;
    unsigned long long length, capacity;
    char local[0x10];
    ~Text() noexcept(false) {
        if (!(capacity & 0x8000000000000000ull)) sub_140175be0(value);
    }
};
struct Source { Text sub_140ad8e20(); };
extern "C" void sub_140debda0(void *p, int *status) {
    int code = *status;
    if (code && sub_140170f40(3, 3, 0))
        sub_140170df0(3, 3, 0, g_1411fe9e0, code, ((Source *)p)->sub_140ad8e20().value);
}
