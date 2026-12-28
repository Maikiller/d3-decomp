typedef struct O O;
typedef struct { char p[0x228]; long (*SetSS)(O*, unsigned, int, int); } VT;
struct O { VT* vt; };
#pragma section("zz", execute, read)
static __declspec(code_seg("zz")) __declspec(noinline) int sub_140388e40(int a);
void sub_140388980(char* t, unsigned s, int a, int b, int c)
{
    (*(O**)(t + 0x4c8))->vt->SetSS(*(O**)(t + 0x4c8), s, 1, sub_140388e40(a));
    (*(O**)(t + 0x4c8))->vt->SetSS(*(O**)(t + 0x4c8), s, 2, sub_140388e40(b));
    (*(O**)(t + 0x4c8))->vt->SetSS(*(O**)(t + 0x4c8), s, 3, sub_140388e40(c));
}
static __declspec(code_seg("zz")) __declspec(noinline) int sub_140388e40(int a)
{
    switch (a) {
    case 1: return 3;
    case 2: return 1;
    case 3: return 2;
    }
    return 3;
}
