extern char g_140fc6ead[];
extern void sub_140171830(int, char *, int, int);
__declspec(noreturn) void sub_140176250(int);
int sub_140592bc0(char *p) {
    if (*(unsigned *)(p + 0x3c) == 0x600df00d)
        return *(int *)(p + 0x24);
    sub_140171830(0, g_140fc6ead, 0x265, 1);
    sub_140176250(1);
}
