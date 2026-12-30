extern "C" char g_1415c3e60[];
extern "C" int sub_14019cd20(char *);
extern "C" char *sub_140197c90(char *);
extern "C" void sub_140513330(char *, int, int);
__forceinline void notify(char *p, int a, int b) { sub_140513330(p, a, b); }
void sub_140476fc0(void) {
    if (sub_14019cd20(g_1415c3e60))
        notify(sub_140197c90(g_1415c3e60), 0, 1);
}
