extern int (*g_140fc1660)(void);
__declspec(noreturn) void sub_14010e990(int);
void sub_140381b80(void) {
    int error = g_140fc1660();
    sub_14010e990(error > 0 ? (error & 0xffff) | 0x80070000 : error);
}
