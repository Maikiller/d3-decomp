void sub_140b2a070(void *, int);
void *memset(void *, int, unsigned __int64);
char sub_140b2d030(char *p, unsigned char type) {
    char *b = p + 0x20;
    if ((char *)*(void **)((char *)b + 0x20) - (char *)*(void **)((char *)b + 0x18) < 0x10) sub_140b2a070(b, 1);
    char *q = (char *)*(void **)((char *)b + 0x18);
    *(void **)((char *)b + 0x18) = q + 0x10;
    memset(q, 0, 0x10);
    *(short *)(q + 0xe) = type + 0x9;
    return 1;
}
