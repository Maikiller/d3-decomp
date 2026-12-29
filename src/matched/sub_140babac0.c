void sub_140b81040(void **, void **, unsigned);

void sub_140babac0(char *p, unsigned i) {
    void **slot = *(void ***)(p + 8) + i;
    sub_140b81040(slot, slot + 1, *(unsigned *)(p + 0x10) - i - 1);
    --*(unsigned *)(p + 0x10);
}
