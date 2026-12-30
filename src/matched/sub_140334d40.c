extern char g_1415ccec0[];
int sub_14019cd20(char *);
char *sub_140197f80(char *);
void sub_140514d10(char *, int, int);
static __forceinline void stop(char *p, int a = -1, int b = 0) { sub_140514d10(p, a, b); }
void sub_140334d40(void) {
    if (sub_14019cd20(g_1415ccec0))
        stop(sub_140197f80(g_1415ccec0));
}
