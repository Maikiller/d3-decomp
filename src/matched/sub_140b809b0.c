extern void sub_140b84cf0(void *, unsigned);

void **sub_140b809b0(void *p, void **src) {
    if ( *(unsigned *)((char *)p + 0x10) == *(unsigned *)((char *)p + 0x14))
        sub_140b84cf0(p, *(unsigned *)((char *)p + 0x10) + 1);
    void **slot = *(void ***)((char *)p + 0x8) + *(unsigned *)((char *)p + 0x10);
    *slot = *src;
    ++ *(unsigned *)((char *)p + 0x10);
    return slot;
}
