extern char g_1413d84c0[];
void *sub_140c74240(void *, int, void *, int);
__declspec(noreturn) void sub_140c74368(void *, void *);
void sub_140c74340(int code, void *message) {
    char error[0x20];
    sub_140c74240(error, code, message, 0);
    sub_140c74368(error, g_1413d84c0);
}
