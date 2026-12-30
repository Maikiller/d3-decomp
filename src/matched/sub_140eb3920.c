extern char g_140fc6ead[];
extern void sub_140171830(int, char *, int, int);
__declspec(noreturn) void sub_140176250(int);
void sub_140eb3920(char *p, int value) {
    if (*(int *)(p+0x58) == 0x600df00d) {
        *(int *)(p+0x34) = value;
        return;
    }
    sub_140171830(0, g_140fc6ead, 0x221, 1);
    sub_140176250(1);
}
