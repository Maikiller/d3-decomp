extern bool sub_14071e310(void *);
extern bool sub_140adc920(void *);

bool sub_14095cee0(char *p) {
    if (!sub_14071e310(p + 0x40) || !sub_14071e310(p + 0x58) || !sub_140adc920(p + 0x8))
        return false;
    return true;
}
