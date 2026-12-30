struct F4 { float f[4]; };
struct __declspec(align(16)) A16 { F4 v; };
extern "C" void *sub_14010e1b0(void*, void*);
extern "C" void sub_140a5f700(void*, void*, void*);
extern "C" void *sub_140a5f7a0(void *p, char *q) {
    A16 t; t.v = *(F4 *)q;
    char tmp[8];
    sub_140a5f700(p, &t, sub_14010e1b0(q+0x10, tmp));
    return p;
}
