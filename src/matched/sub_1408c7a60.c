extern void sub_1401754a0(void *, void *, unsigned __int64);
extern const char g_140fc6ead[];
extern void sub_140171830(int, const char *, int, int);
extern __declspec(noreturn) void sub_140176250(int);
void sub_1408c7a60(void *out, char **src, unsigned __int64 *left)
{
    if (*left < 0x10) {
        sub_140171830(0, g_140fc6ead, 0x17e, 1);
        sub_140176250(1);
    }
    sub_1401754a0(out, *src, 0x10);
    *src += 0x10;
    *left -= 0x10;
}
