#define I(p,n) (*(int *)((char *)(p) + (n)))
extern int sub_14019cd20(char *), sub_140268a00(char *);
extern char * sub_140197cc0(char *), *g_14166efb8;
void sub_14030a470(char * p) {
    if (sub_14019cd20(p)) {
        int value = sub_140268a00(sub_140197cc0(p));
        if (g_14166efb8) I(g_14166efb8,0xca8) = value;
    }
}
