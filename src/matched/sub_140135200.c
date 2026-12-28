typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
struct Ctx { void *q0; void *q8; void *q10; void *q18; char p[0x29]; u8 f49; char p2[6]; };
char sub_140134db0(void *a, void *b, const char *s, int z, Ctx *c);
void *sub_140136200(void *a, void *b);
int sub_1401381e0(void *a, void *b, void *c);
int sub_140138e00(Ctx *c, void *p);
extern const char g_140fc7250[];
int sub_140135200(void *a, void *b)
{
    Ctx c;
    if (sub_140134db0(a, b, g_140fc7250, 0, &c)) {
        do {
            void *k = c.q10;
            void *h = sub_140136200(c.q18, c.q0);
            int r = sub_1401381e0(c.q8, k, h);
            if (r != 1 || !c.f49) return r;
        } while (sub_140138e00(&c, b) == 1);
    }
    return -1;
}
