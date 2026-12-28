struct Str { void* p; Str(const char*); ~Str(); };
extern const char kA[], kB[], kEmpty[];
void log_assert(int, const char*, int, int);
__declspec(noreturn) void die(int);
Str f(int t)
{
    switch (t) {
    case 2: return Str(kA);
    case 1: return Str(kB);
    case 0: return Str(kA);
    default: log_assert(0, kEmpty, 0xe1, 1); die(1);
    }
}
