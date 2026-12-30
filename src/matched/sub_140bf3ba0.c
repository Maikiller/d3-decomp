extern int sub_140c04ef0(void *, void *, unsigned char, void *, void *);
extern int sub_140bf1930(void *, unsigned, int, int);
extern void sub_140c1ad60(const char *, int, const char *, int, const char *, ...);
extern void sub_140befd70(char *, void *);
extern const char *sub_140be2690(int);
extern char g_14117eee8[], g_140fc6ead[], g_14117daf8[], g_14117ef20[];
struct Table { char d[0x78]; };
int sub_140bf3ba0(char *self, unsigned idx, void *key, unsigned char type, void *a, void *b) {
    int r = sub_140c04ef0((Table *)(self + 0x1d0) + idx, key, type, a, b);
    if (r == 0xf) {
        r = sub_140bf1930(self, idx, 0, 0);
        if (r) {
            sub_140c1ad60(g_14117daf8, 0x4, g_140fc6ead, 0, g_14117eee8, idx);
            return r;
        }
        r = sub_140c04ef0((Table *)(self + 0x1d0) + idx, key, type, a, b);
    }
    if (type == 0x3 && r == 0x2)
        r = 0;
    else
    if (r) {
        char hex[0x18];
        sub_140befd70(hex, key);
        sub_140c1ad60(g_14117daf8, 0x4, g_140fc6ead, 0, g_14117ef20, hex, type, r, sub_140be2690(r));
    }
    return r;
}
