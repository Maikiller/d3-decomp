struct Result {
    char *ptr; unsigned __int64 state[3];
};
void sub_140df1440(char *, struct Result *, char *);
char *sub_140defef0(char *p, char *arg) {
    struct Result result;
    sub_140df1440(p + 0x58, &result, arg);
    return result.ptr ? result.ptr + 0x30 : 0;
}
