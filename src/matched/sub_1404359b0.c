extern char g_141530f20, g_1415308f0, g_141530b00, g_141530d10;
extern int sub_14019cd20(char *);
extern void *sub_140197c40(char *);
typedef void (*Method)(void *, int);
void sub_1404359b0(int value) {
    if (sub_14019cd20(&g_141530f20)) {
        void *obj = sub_140197c40(&g_141530f20);
        (*(Method **)obj)[0x128 / sizeof(Method)](obj, value);
    }
    if (sub_14019cd20(&g_1415308f0)) {
        void *obj = sub_140197c40(&g_1415308f0);
        (*(Method **)obj)[0x128 / sizeof(Method)](obj, value);
    }
    if (sub_14019cd20(&g_141530b00)) {
        void *obj = sub_140197c40(&g_141530b00);
        (*(Method **)obj)[0x128 / sizeof(Method)](obj, value);
    }
    if (sub_14019cd20(&g_141530d10)) {
        void *obj = sub_140197c40(&g_141530d10);
        (*(Method **)obj)[0x128 / sizeof(Method)](obj, value);
    }
}
