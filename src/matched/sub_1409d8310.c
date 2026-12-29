extern char *g_141809bb8;
extern void sub_140af9460(int, void *, void *);
extern void sub_140af93d0(int, void *, void *);
extern void sub_140b04570(void *, void *);

__forceinline bool has_1(char *p) { return (*(unsigned *)(p + 0x10) & 2u) != 0; }
__forceinline bool has_2(char *p) { return (*(unsigned *)(p + 0x10) & 4u) != 0; }
__forceinline bool has_3(char *p) { return (*(unsigned *)(p + 0x10) & 8u) != 0; }
void sub_1409d8310(char *p, void *out) {
    if (*(unsigned char *)(p + 0x10) & 1) {
        void *field = *(void **)(p + 0x18);
        if (!field) field = *(void **)(g_141809bb8 + 0x18);
        sub_140af9460(2, field, out);
    }
    if (has_1(p)) {
        void *field = *(void **)(p + 0x20);
        if (!field) field = *(void **)(g_141809bb8 + 0x20);
        sub_140af9460(3, field, out);
    }
    if (has_2(p)) {
        void *field = *(void **)(p + 0x28);
        if (!field) field = *(void **)(g_141809bb8 + 0x28);
        sub_140af9460(4, field, out);
    }
    if (has_3(p))
        sub_140af93d0(7, *(void **)(p + 0x30), out);
    char *ext = *(char **)(p + 8);
    if (ext && *(void **)(ext + 8)) sub_140b04570(p + 8, out);
}
