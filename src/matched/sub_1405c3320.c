struct Block { int fields[4]; };
extern void sub_1402a3430(void *,void *), sub_1404474a0(void *,void *);
void sub_1405c3320(char *p,char *src) {
    char *dst = p + 0x210;
    sub_1402a3430(dst,src);
    *(unsigned char *)(dst + 0xa8) = *(unsigned char *)(src + 0xa8);
    *(struct Block *)(dst + 0xb0) = *(struct Block *)(src + 0xb0);
    *(int *)(dst + 0xc0) = *(int *)(src + 0xc0);
    *(int *)(dst + 0xc4) = *(int *)(src + 0xc4);
    sub_1404474a0(dst + 0xc8,src + 0xc8);
}
