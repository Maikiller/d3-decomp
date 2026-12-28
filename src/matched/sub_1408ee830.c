struct V { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual bool e(); };
inline bool hb(const char *m, int i) { return (*(const unsigned *)(m + 0x10) & (1u << i)) != 0; }
extern "C" {
extern char *g_141804f70;
unsigned char sub_14071e310(void *);
bool sub_1408ee830(char *m)
{
    if (hb(m, 0)) {
        V *s = *(V **)(m + 0x18);
        if (!s) s = *(V **)(g_141804f70 + 0x18);
        if (!s->e())
            return false;
    }
    return sub_14071e310(m + 0x20) != 0;
}
}
