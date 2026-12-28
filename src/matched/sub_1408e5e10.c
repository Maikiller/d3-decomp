extern void f_8e6190(void *, void *, int *, float);
extern void f_8e7ae0(void *, void *, int *, float);
extern void f_8e7c60(void *, void *, int *, float);
extern void f_8e5f00(void *, void *, int *, float, int);
extern void f_8e6af0(void *, void *, int *, float);
extern void f_8e7fe0(void *, void *, int *, float);
extern void f_8e7050(void *, void *, int *, float);
extern void f_8e6370(void *, void *, int *, float);
extern void f_8e65c0(void *, void *, int *, float);
extern void f_171830(int, const char *, int, int);
extern __declspec(noreturn) void f_176250(int);
void f(void *a, void *b, int *c, float d)
{
    d *= *(float *)((char *)c + 0x74);
    switch (*c) {
    case 1: f_8e6190(a, b, c, d); break;
    case 2: case 8: f_8e7ae0(a, b, c, d); break;
    case 5: f_8e7c60(a, b, c, d); break;
    case 3: f_8e5f00(a, b, c, d, 0); break;
    case 4: f_8e5f00(a, b, c, d, 1); break;
    case 6: f_8e6af0(a, b, c, d); break;
    case 7: case 12: f_8e7fe0(a, b, c, d); break;
    case 9: f_8e7050(a, b, c, d); break;
    case 10: f_8e6370(a, b, c, d); break;
    case 11: f_8e65c0(a, b, c, d); break;
    default:
        f_171830(0, "", 0x4ab, 1);
        f_176250(1);
    }
}
