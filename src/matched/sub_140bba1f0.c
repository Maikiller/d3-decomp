unsigned char sub_140b8de10(unsigned char);
int sub_140b7cc90(unsigned char *,unsigned char);
int sub_140bba1f0(unsigned char *p,unsigned char change) {
    if (change) p[0x1dc] = sub_140b8de10(p[0x1dc]);
    return sub_140b7cc90(p,p[0x1dc]);
}
