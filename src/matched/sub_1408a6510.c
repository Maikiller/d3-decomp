extern void sub_140174030(void *pool, void *p);
extern void sub_140171830(int a, const char *file, int line, int d);
extern __declspec(noreturn) void sub_140176250(int a);
void sub_1408a6510(char *pools, int **pp)
{
    int *p = *pp;
    switch ((unsigned)*p) {
    case 8: sub_140174030(pools, p); break;
    case 0x20: sub_140174030(pools + 0x30, p); break;
    case 0x80: sub_140174030(pools + 0x60, p); break;
    case 0x200: sub_140174030(pools + 0x90, p); break;
    case 0x400: sub_140174030(pools + 0xc0, p); break;
    case 0x8000: sub_140174030(pools + 0xf0, p); break;
    default:
        sub_140171830(0, "", 0x2f7, 1);
        sub_140176250(1);
    }
    *pp = 0;
}
