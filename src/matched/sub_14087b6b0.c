__forceinline bool has_2(char *p) { return (*(unsigned *)(p + 0x10) & 2u) != 0; }
__forceinline bool has_3(char *p) { return (*(unsigned *)(p + 0x10) & 4u) != 0; }
extern "C" {
    void sub_140b04570(void *, unsigned char *);
    void sub_140af9460(int, void *, unsigned char *);
    extern char *g_1417a8fb0;
    void sub_140af9260(int, int, unsigned char *);
    void sub_140af93d0(int, void *, unsigned char *);

    void sub_14087b6b0(char *p, unsigned char *out) {
        if (*(unsigned char *)(p + 0x10) & 1) {
            void *value = *(void **)(p + 0x18);
            if (!value) value = *(void **)(g_1417a8fb0 + 0x18);
            sub_140af9460(1, value, out);
        }
        if (has_2(p)) {
            sub_140af9260(2, *(int *)(p + 0x28), out);
        }
        if (has_3(p)) {
            sub_140af93d0(3, *(void **)(p + 0x20), out);
        }
        char *unknown = *(char **)(p + 8);
        if (unknown && *(void **)(unknown + 8))
            sub_140b04570(p + 8, out);
    }
}
