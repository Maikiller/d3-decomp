unsigned short sub_1409f9cf0(char *p) {
    if ((*(unsigned short (**)(char *))(*(char **)p + 0x38))(p) == 0xffff)
        return 0xffff;
    unsigned short value = *(unsigned short *)*(char * *)(p + 0x10);
    *(char * *)(p + 0x10) += 2;
    return value;
}
