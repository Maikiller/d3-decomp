struct Str { void *d; void init(const char *s); Str(const char *s) { init(s); } Str(const Str &); ~Str(); };
struct T { Str get(); };

Str T::get()
{
    return Str("D3_GeneralChat");
}
