typedef unsigned char u8;
void* sub_1401158c0(void*, int*, int);
u8 sub_140114c30(void*, int, void*, int, void*, int);
void sub_140175be0(void*, int, const char*, int, void*);
extern const char g_140fc6ead[];
u8 sub_1401163d0(u8* p, unsigned n, void* a, int b, void* c, int d)
{
    if (n >= 0x20) {
        u8 t = p[3];
        if (t == 4) {
            int len = n - 0x18;
            void* q = sub_1401158c0(p + 0x18, &len, 0x18);
            u8 r = sub_140114c30(q, len, a, b, c, d);
            sub_140175be0(q, 0, g_140fc6ead, 0, 0);
            return r;
        }
        if (t == 2) return sub_140114c30(p + 0x18, n - 0x18, a, b, c, d);
    }
    return 0;
}
