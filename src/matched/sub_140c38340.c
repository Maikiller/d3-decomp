extern void *sub_140c74392(void *, int, unsigned __int64);
extern void sub_140c39820(char *, int, int);
void sub_140c38340(char *p) {
    sub_140c74392(p, 0, 0x1b0);
    *(__int64 *)(p + 0x1b0) = 1;
    sub_140c39820(p + 0x78, 0, 0);
}
