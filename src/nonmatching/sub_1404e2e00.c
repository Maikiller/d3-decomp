struct P { int p0[3]; int xc; char s10[8]; char s18[12]; float f24; char s28[0xc]; int x34; int x38; int x3c; int x40; float f44,f48,f4c,f50,f54,f58; };
extern "C" void f1407e8680(void* a, int b, void* c, int d, int e, int f, float g, void* h, void* i, int j, float k, float l, float m, float n, float o, float q);
extern "C" void f1404e2710(void* a, float b, int c);
extern "C" void sub_1404e2e00(char* a, P* p)
{
    *(int*)(a + 8) = 1;
    f1407e8680(a, p->xc, p->s18, p->x34 | 0x20, p->x38, p->x3c, p->f24, p->s28, p->s10, p->x40, p->f44, p->f48, p->f4c, p->f50, p->f54, p->f58);
    f1404e2710(a, 0.0f, 2);
}
