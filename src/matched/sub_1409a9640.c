struct Unk { void *p; __int64 q; };
inline bool hb(const char *m, int i) { return (*(const unsigned *)(m + 0x10) & (1u << i)) != 0; }
extern "C" {
void sub_140af92b0(int, int, void *);
void sub_140b04570(void *, void *);
void sub_1409a9640(char *m, void *o)
{
    if (hb(m, 0))
        sub_140af92b0(1, *(int *)(m + 0x18), o);
    if (hb(m, 1))
        sub_140af92b0(2, *(int *)(m + 0x1c), o);
    if (hb(m, 2))
        sub_140af92b0(3, *(int *)(m + 0x20), o);
    Unk *u = *(Unk **)(m + 0x8);
    if (u && u->q)
        sub_140b04570(m + 0x8, o);
}
}
