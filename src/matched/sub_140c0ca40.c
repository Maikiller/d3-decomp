extern void sub_140c158d0(void *);
extern void sub_140c15900(void *);
void sub_140c0ca40(char *p, __int64 n) {
    sub_140c158d0(p);
    *(__int64 *)(p + 0x68) += n;
    sub_140c15900(p);
}
