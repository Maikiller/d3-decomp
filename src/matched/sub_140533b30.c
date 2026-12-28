struct Str { char b[0x20]; Str(const char* s); ~Str(); };
struct D { char pad[0x18]; int flag; __forceinline void set(const Str& t); };
void sub_14017dba0(D* dst, const Str& s);
__forceinline void D::set(const Str& t) { flag = 1; sub_14017dba0(this, t); }
extern "C" void sub_140533b30(char* o, int b, const char* s)
{
    char* c = *(char**)(*(char**)(o + 8) + 0x150);
    if (!c) return;
    *(int*)(c + 0x50) = b;
    if (*(int*)(c + 0xb8) != 1) return;
    if (s && *s) {
        *(int*)(c + 0xb8) = 1;
        ((D*)(c + 0xd8))->set(Str(s));
    } else {
        *(int*)(c + 0xb8) = 1;
        *(int*)(c + 0xf0) = 0;
    }
}
