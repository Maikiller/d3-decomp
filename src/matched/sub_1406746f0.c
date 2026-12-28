char* sub_1405db520(void);
void* sub_140608970(void* p);
void sub_14095a2d0(void* s);
struct Str { char b[0x30]; ~Str(); };
struct Src { Str name(); };
__int64 sub_140e05d00(void* a, Str* s);
extern "C" int sub_1406746f0(char* o)
{
    if (!*(void**)(o + 0x10)) return 0;
    void* g = sub_140608970(*(void**)(sub_1405db520() + 0x430));
    Str s = ((Src*)o)->name();
    return (int)sub_140e05d00(g, &s);
}
