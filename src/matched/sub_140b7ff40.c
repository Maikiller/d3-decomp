void sub_140c158d0(void *);
void sub_140c15900(void *);
void *sub_140c1d5f0(void *);
void *sub_140b7ff40(char *p) {
    void *result;
    sub_140c158d0(p+0x98);
    result = sub_140c1d5f0(p);
    sub_140c15900(p+0x98);
    return result;
}
