struct Unk { void *p; __int64 q; };
inline bool hb(const char *m, int i) { return (*(const unsigned *)(m + 0x10) & (1u << i)) != 0; }
extern "C" {
extern char *g_1418095f0;
int sub_14071f1a0(void *);
int sub_140af83c0(unsigned);
int sub_140af8400(void *);
int sub_140b01e10(void *);
}
inline int VS(unsigned v) { return v < 0x80 ? 1 : sub_140af83c0(v); }
inline int MS(int n) { return n + VS(n); }
extern "C" int sub_1409aead0(char *m)
{
    int total = 0;
    if (*(unsigned *)(m + 0x10) & 0xff) {
        if (hb(m, 0)) {
            void *s = *(void **)(m + 0x18);
            if (!s) s = *(void **)(g_1418095f0 + 0x18);
            int n = sub_14071f1a0(s);
            total += 1 + MS(n);
        }
        if (hb(m, 1))
            total += 1 + sub_140af8400(*(void **)(m + 0x20));
    }
    Unk *u = *(Unk **)(m + 0x8);
    if (u && u->q)
        total += sub_140b01e10(m + 0x8);
    *(int *)(m + 0x14) = total;
    return total;
}
