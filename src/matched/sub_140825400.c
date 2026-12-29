#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
inline bool hasbit(const void* m, int i) { return (U(m,0x10) & (1u << (i % 32))) != 0; }
struct Msg;
extern "C" char *g_1417a3c58;
void sub_140af9460(int, const void *, void *);
void sub_140af93d0(int, const void *, void *);
void sub_140af9030(int, bool, void *);
void sub_140b04570(void *, void *);
inline const void *child(const char *m) {
    const void *c = *(void **)(m + 0x18);
    return c ? c : *(void **)(g_1417a3c58 + 0x18);
}
void sub_140825400(char *p, void *out) {
    if (hasbit(p, 0))
        sub_140af9460(1, child(p), out);
    if (hasbit(p, 1))
        sub_140af93d0(2, *(void **)(p + 0x20), out);
    if (hasbit(p, 2))
        sub_140af9030(3, *(bool *)(p + 0x28), out);
    char *u = *(char **)(p + 0x8);
    if (u && *(__int64 *)(u + 0x8))
        sub_140b04570(p + 0x8, out);
}
