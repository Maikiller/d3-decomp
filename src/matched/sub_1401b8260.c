extern "C" void sub_140116770(void *);
extern "C" void sub_140117ab0(void *, void *, int);
extern "C" void sub_1401159b0(void *, void *);
struct E { int a; char b[0x14]; };
struct O { char pad[0x98]; E e[2]; };
extern "C" void sub_1401b8260(void *unused, O *o, void *out)
{
    char ctx[0x60];
    sub_140116770(ctx);
    char *p = (char *)o + 0x98;
    for (int i = 0; i < 2; i++) {
        sub_140117ab0(ctx, p, 4);
        sub_140117ab0(ctx, p + 4, 8);
        p += 0x18;
    }
    sub_1401159b0(ctx, out);
}
