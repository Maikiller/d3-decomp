int a(void*); void b(void*); extern char *G; void f(void*, int, float);
void sub_1403c38f0(unsigned char *p) {
    if ((p[0xc58] & 1) && a(p)) b(p);
    f(p + 0xc7c, *(int*)(p + 0xc78), *(float*)(G + 0x30));
}
