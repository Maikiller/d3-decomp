struct Unk { void *p; __int64 q; };
inline bool hb(const char *m, int i) { return (*(const unsigned *)(m + 0x10) & (1u << i)) != 0; }
extern "C" {
extern char *g_14175fc30;
unsigned char *sub_140747de0(int, void *, unsigned char *);
unsigned char *sub_140747e60(int, void *, unsigned char *);
unsigned char *sub_140b046f0(void *, unsigned char *);
unsigned char *sub_140750cf0(char *m, unsigned char *t)
{
    if (hb(m, 0)) {
        void *s = *(void **)(m + 0x18);
        if (!s) s = *(void **)(g_14175fc30 + 0x18);
        t = sub_140747de0(1, s, t);
    }
    if (hb(m, 1)) {
        void *s = *(void **)(m + 0x20);
        if (!s) s = *(void **)(g_14175fc30 + 0x20);
        t = sub_140747e60(2, s, t);
    }
    Unk *u = *(Unk **)(m + 0x8);
    if (u && u->q)
        return sub_140b046f0(m + 0x8, t);
    return t;
}
}
