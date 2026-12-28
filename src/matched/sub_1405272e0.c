void sub_1407f8670(void* s);
struct Str { char b[0x30]; Str(); ~Str(); };
void* sub_1404a01a0(void* p);
int sub_140527110(void* a, void* b, Str* s);
int sub_14080a400(Str* s, int b);
extern "C" int sub_1405272e0(char* o, int b)
{
    if (!*(void**)(o + 0x10)) return 0;
    Str s;
    return sub_140527110(o, sub_1404a01a0(*(void**)(o + 8)), &s) ? sub_14080a400(&s, b) : 0;
}
