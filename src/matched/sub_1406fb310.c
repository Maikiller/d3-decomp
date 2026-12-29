int sub_1406fd430(void *);
void sub_1407008b0(void *, int);
struct Info { int pad[2]; volatile int flags; };
struct Entry { __int64 pad[2]; Info *info; };
Entry *sub_1406fb900(void *, int, int, int, int);
void sub_140171830(int, const char *, int, int);
__declspec(noreturn) void sub_140176250(int);
Entry *sub_1406fb310(void *p, int id, int a, int b) {
    int old = sub_1406fd430(p);
    if (old != id) {
        sub_1407008b0(p, id);
        Entry *result = sub_1406fb900(p, old, a, b, 0);
        Info *info = result->info;
        info->flags |= 2;
        return result;
    }
    sub_140171830(0, "", 0x130d, 1);
    sub_140176250(1);
}
