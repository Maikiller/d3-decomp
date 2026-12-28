void sub_140171830(int, const char*, int, int);
__declspec(noreturn) void sub_140176250(int);
int sub_14073de60(int a)
{
    int r;
    switch (a) {
    case 0: r = 1; break;
    case 1: r = 2; break;
    case 2: r = 3; break;
    case 3: r = 4; break;
    default:
        r = 1;
        sub_140171830(0, "", 0x29a, r);
        sub_140176250(r);
    }
    return r;
}
