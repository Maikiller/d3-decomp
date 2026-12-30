extern void sub_140c9cb40(char *, float, int, unsigned char, unsigned char);
void sub_140ca2da0(char *p) {
    char *obj = *(char **)(p + 0x210);
    sub_140c9cb40(obj, *(float *)(obj + 0x90), 0x40, !(*(unsigned short *)(p + 0x5c) & 0x400), 1);
}
