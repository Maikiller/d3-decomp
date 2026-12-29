extern "C" { extern char *g_1414150b0; extern char g_1411b9030[]; void sub_140c7a7e0(void *, void *, const char *, int); }
struct A { char a[8]; };
struct B { char b; };
struct D : A, B { char pad[0x327]; void *slot; };
extern "C" int sub_140d06a50(B *p)
{
    D *d = static_cast<D *>(p);
    if (d->slot) {
        sub_140c7a7e0(*(void **)(g_1414150b0 + 0xd8), d->slot, g_1411b9030, 0x97);
        d->slot = 0;
    }
    return 0;
}
