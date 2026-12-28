#pragma code_seg(push, ".dtor")
struct Str { char b[0x18]; ~Str(); void assign(Str* s); };
extern "C" int f140701fe0(int a);
Str f140701160(int id, const char* s);
extern "C" const char s14104a538[];
struct X { char b[0x40]; ~X(); };
struct Obj {
    char p[0x10]; Str s1; Str s2; Str s3; Str s4; Str s5; char pad[8]; X x;
    Obj();

};
#pragma code_seg(pop)
struct W { char p[0x28]; void* w; };
extern "C" W* f14036fb10(void);
void f1401bddd0(void* w, Obj* a);
extern "C" void sub_14036e5f0(void)
{
    Str s = f140701160(f140701fe0(0x382), s14104a538);
    Obj o;
    o.s3.assign(&s);
    f1401bddd0(f14036fb10()->w, &o);
}
