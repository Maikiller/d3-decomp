char* sub_1405db520(void);
void* sub_14056df00(void* p);
struct Str { char b[0x40]; Str(); ~Str(); };
int sub_140526ef0(void* a, void* b, Str* s);
void sub_140674860(void* a, Str* s);
extern "C" int sub_1406915b0(void* a, void* b, void* c)
{
    void* g = sub_14056df00(sub_1405db520());
    Str s;
    if (sub_140526ef0(g, b, &s)) {
        sub_140674860(c, &s);
        return 1;
    }
    return 0;
}
