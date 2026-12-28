struct Buf { char d[0x20]; Buf(); ~Buf(); };
extern int sub_140170f40(int cat, int lvl, int c);
extern void sub_140170df0(int cat, int lvl, int c, const char *fmt, ...);
extern const char *sub_140170710(void *msg);
extern void sub_14017de10(Buf *b, const char *fmt, const char *file, int line, const char *x);
extern const char *sub_14017dce0(Buf *b);
extern void sub_140171830(int a, const char *file, int line, int d);
extern __declspec(noreturn) void sub_140176250(int a);
extern const char fmt_1410db2e0[];
void sub_1408a5e10(int type, const char *file, int line, void **msg)
{
    switch (type) {
    case 2:
        if (sub_140170f40(5, 3, 0))
            sub_140170df0(5, 3, 0, fmt_1410db2e0, file, line, *msg);
        break;
    case 0:
    case 1:
        if (sub_140170f40(2, 3, 0))
            sub_140170df0(2, 3, 0, fmt_1410db2e0, file, line, *msg);
        break;
    case 3: {
        Buf b;
        sub_14017de10(&b, fmt_1410db2e0, file, line, sub_140170710(msg));
        if (sub_140170f40(5, 3, 0))
            sub_140170df0(5, 3, 0, sub_14017dce0(&b));
        sub_140171830(0, "", 0x99, 1);
        sub_140176250(1);
    }
    }
}
