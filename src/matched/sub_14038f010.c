void log_assert(int, const char*, int, int);
__declspec(noreturn) void die(int);
extern const char kEmpty[];
int f(int x)
{
    int r;
    switch (x) {
    case 0: r = 0; break;
    case 1: r = 1; break;
    case 2: r = 2; break;
    case 3: r = 3; break;
    case 4: r = 4; break;
    case 5: r = 5; break;
    default: r = 1; log_assert(0, kEmpty, 0xdf6, r); die(r);
    }
    return r;
}
