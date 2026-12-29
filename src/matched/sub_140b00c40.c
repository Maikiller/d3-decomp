extern void sub_140b00b50(void *);
extern void sub_140b013c0(void *, void *);

void sub_140b00c40(void *dest, void *src) {
    if (dest != src) {
        sub_140b00b50(src);
        sub_140b013c0(dest, src);
    }
}
