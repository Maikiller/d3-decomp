extern void *sub_1407cfe50(void *);
extern void sub_1408a0800(void *, char *, char *, unsigned short);
void sub_1407d08c0(unsigned short **p, char *data) {
    unsigned short id = **p;
    void *ctx = sub_1407cfe50(p);
    sub_1408a0800(ctx, data, data + 0x8, id);
}
