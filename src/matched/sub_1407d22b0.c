extern int g_141707b10;
extern void **(*g_140fc18f0)(int);
extern char *sub_140172fc0(char *);
extern void sub_140175490(char *,int);
char *sub_1407d22b0(void) {
    char **obj = (char **)*g_140fc18f0(g_141707b10);
    char *owner = *(char **)(*obj + 0x138);
    char *v = sub_140172fc0(owner + 0x60);
    sub_140175490(v, 0x28);
    *(void **)v = 0;
    *(void **)(v + 0x8) = 0;
    *(int *)(v + 0x10) = 0;
    *(void **)(v + 0x18) = owner + 0xc0;
    return v;
}
