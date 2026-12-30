extern void *g_141707b00;
extern char sub_140fc6ead[];
void sub_14017c810(void *);
void sub_140171830(int, const char *, int, int);
__declspec(noreturn) void sub_140176250(int);
void sub_14071d9f0(void) {
    if (g_141707b00) sub_14017c810(g_141707b00);
    else {
        sub_140171830(0, sub_140fc6ead, 0x9e, 1);
        sub_140176250(1);
    }
}
