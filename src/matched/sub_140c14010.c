extern float g_140fce4fc;
extern char g_141181498[];
void sub_140be9a40(void *, int, const char *, int, float);
void *sub_140c128f0(void *, unsigned);
void sub_140c74374(void *, void *, size_t);
void sub_140180ca0(void *, void *);
void sub_140c14010(char *p) {
    sub_140be9a40(*(void **)(p + 8), 0, g_141181498, 1, g_140fce4fc);
    unsigned capacity = *(unsigned *)(p + 0x134) * 2;
    void *data = sub_140c128f0(*(void **)p, capacity);
    void **slot = (void **)(p + 0x128);
    sub_140c74374(data, *slot, (size_t)*(unsigned *)(p + 0x130) << 4);
    if (*slot != p + 0x28) sub_140180ca0(*(void **)p, *slot);
    *slot = data;
    *(unsigned *)(p + 0x134) = capacity;
}
