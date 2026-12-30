int sub_140c5a990(void *,unsigned char,unsigned char *,int);
int sub_140c5a950(char *p) {
    unsigned char data[9] = {0};
    data[0] = 3;
    *(unsigned short *)(data+1) = *(unsigned short *)(*(char **)(p+0x1a8)+0x12);
    return sub_140c5a990(p,4,data,9);
}
