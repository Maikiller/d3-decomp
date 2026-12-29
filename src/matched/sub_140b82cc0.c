extern unsigned char sub_140b7d000(char *, void *, int);
extern void sub_140b83900(char *, unsigned char);
void sub_140b82cc0(char *p, char *src, void *arg) {
    unsigned char ok = sub_140b7d000(src + 0x8, arg, 0);
    *(__int64 *)(p + 0xf0) = 0;
    sub_140b83900(p, ok);
}
