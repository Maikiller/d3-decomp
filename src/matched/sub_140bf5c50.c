extern void sub_140bfc910(void *);
extern int sub_140bfbdd0(void *);

void sub_140bf5c50(char *p) {
    sub_140bfc910(p + 0x38);
    if (!sub_140bfbdd0(p + 0x38)) p[0xed] = 1;
}
