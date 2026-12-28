struct Str { char d[0x18]; Str(); ~Str(); const char* c_str(); void format(const char*, ...); };
Str get_name();
struct Item { char pad[0x84]; char name[0x238 - 0x84]; };
struct Desc { char pad[0x20]; Item* items; };
int call_a(void*, int, int, const char*, Desc*, int);
extern const char kFmt[];
int f(void* self, Desc* d, int idx)
{
    Item* it = &d->items[idx];
    Str s;
    s.format(kFmt, get_name().c_str(), it->name);
    return call_a(self, 0, 0, s.c_str(), d, idx);
}
