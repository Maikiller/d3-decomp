extern void sub_140b81040(void **, void **, int);
void sub_140b81c50(char *p, unsigned i) {
    unsigned n = *(unsigned *)(p+0x10);
    if (i < n-1) {
        void **data = *(void ***)(p+8);
        sub_140b81040(data+i, data+(__int64)n-1, 1);
    }
    --*(unsigned *)(p+0x10);
}
