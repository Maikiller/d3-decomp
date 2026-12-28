extern "C" bool sub_14071e310(void *);
extern "C" char sub_140adc920(void *);
extern "C" bool sub_14095cfc0(char *p) {
    if (sub_14071e310(p + 0x38)) return sub_140adc920(p + 0x8) != 0;
    return false;
}
