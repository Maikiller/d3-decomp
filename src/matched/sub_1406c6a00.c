extern int sub_1406c6a40(void);
extern void sub_1404aeb90(int, void *, int);
void sub_1406c6a00(int id) {
    if (sub_1406c6a40()) {
        struct { __int64 code; int value; } msg = {0x9f6, 0};
        sub_1404aeb90(id, &msg, 0);
    }
}
