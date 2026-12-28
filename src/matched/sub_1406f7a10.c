struct B;
struct O { virtual void v0(); };
typedef void (*F)(void *, void *, void *);
struct B { char pad[0x38]; void ***o; };
void sub_1401888e0(void *, B *, void *);
void sub_1406f7a10(void *a, B *b, void *c)
{
    sub_1401888e0(a, b, c);
    ((F)(*b->o)[0x120 / 8])(b->o, b, c);
}
