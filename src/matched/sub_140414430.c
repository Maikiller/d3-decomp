char *sub_140197d90(void);
void *sub_140197fb0(void *);
int sub_1404126c0(void *, void *);
int sub_140414430(void *arg) {
    void *target = sub_140197fb0(sub_140197d90() + 0x238);
    return sub_1404126c0(target, arg);
}
