char* sub_1405db520(void);
void* sub_140608970(void* p);
char sub_140e06b90(void* p);
struct Src; Src& sub_1404a01a0(void* p);
void sub_1409356b0(void* s);
struct Str { char b[0x28]; Str(); ~Str(); };
struct Src { Str name(); };
void sub_140628100(void* a, const Str& s);
extern "C" void sub_140628410(char* o)
{
    if (sub_140e06b90(sub_140608970(*(void**)(sub_1405db520() + 0x430)))) {
        sub_140628100(o, sub_1404a01a0(*(void**)(o + 8)).name());
    }
}
