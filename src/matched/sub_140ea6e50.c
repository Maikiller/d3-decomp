int sub_140ea6dd0(void *);
__declspec(noreturn) void sub_140ea8b90(void *, int);
int sub_140ea6e50(void *p) {
    int result = sub_140ea6dd0(p);
    if (!result)
        sub_140ea8b90(p, -240);
    return result;
}
