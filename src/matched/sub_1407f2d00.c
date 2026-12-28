extern "C" void f140171830(int a, const char* b, int c, int d);
extern "C" __declspec(noreturn) void f140176250(int c);
extern "C" const char s140fc6ead[];
extern "C" int sub_1407f2d00(int id, int* out)
{
    switch (id) {
    case 0x113: *out = 0; return 0;
    case 0x114: *out = 1; return 0;
    case 0x115: *out = 0; return 1;
    case 0x116: *out = 1; return 1;
    case 0x117: *out = 0; return 2;
    case 0x118: *out = 1; return 2;
    case 0x119: *out = 0; return 3;
    case 0x11a: *out = 1; return 3;
    case 0x11b:
    case 0x11c:
    case 0x11d: return -1;
    }
    f140171830(0, s140fc6ead, 0x772, 1);
    f140176250(1);
}
