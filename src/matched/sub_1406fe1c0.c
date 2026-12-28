typedef unsigned char u8; typedef unsigned long long u64;
typedef struct Obj { char p[0x28]; u8 flags; } Obj;
void sub_1406fe060(Obj*);
void* sub_1406fb760(Obj*, int, int, int, int);
void* sub_1406fba60(Obj*, int, int, int, int);
void* sub_1406fe130(Obj*, void*);
void sub_1406ff840(Obj*);
void* sub_1406fe1c0(Obj* o, int a, int b)
{
    if (o->flags & 2) {
        void* n;
        void* r;
        sub_1406fe060(o);
        n = sub_1406fb760(o, a, 0, b, 0);
        if (!n) { sub_1406ff840(o); return 0; }
        r = sub_1406fe130(o, *(void**)((char*)n + 0x10));
        sub_1406ff840(o);
        return r;
    } else {
        void* n = sub_1406fba60(o, a, 0, b, 0);
        if (n) return sub_1406fe130(o, *(void**)((char*)n + 0x10));
        return 0;
    }
}
