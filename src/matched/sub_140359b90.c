extern char g_1415159e0;
char *sub_140198350(char *);
void sub_140359b90(char *p) {
    *(char **)(p + 0x88) = sub_140198350(&g_1415159e0);
    *(int *)(p + 0x80) = 1;
}
