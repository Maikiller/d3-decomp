struct Str { char b[0x18]; Str(); ~Str(); const char *c_str(); void format(const char *fmt, ...); };
Str GetPath();
struct Item { char p[0x84]; char name[0x238 - 0x84]; };
struct Arr { char p[0x20]; Item *items; };
struct Obj;
struct Vt { char p[0x550]; int (*call)(Obj *, int, int, const char *, Arr *, int); };
struct Obj { Vt *vt; };
int f(Obj *obj, Arr *a, int idx)
{
    Item *it = &a->items[idx];
    Str s;
    s.format("%s%s", GetPath().c_str(), it->name);
    return obj->vt->call(obj, 0, 0, s.c_str(), a, idx);
}
