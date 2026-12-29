extern int g_141707b10;
extern char ***(*g_140fc18f0)(int);
void sub_140172fc0(char *);
void sub_1407d2250(void) {
    char *p = **g_140fc18f0(g_141707b10);
    sub_140172fc0(*(char **)(p + 0x138) + 0x120);
}
