void sub_1401ba4e0(void*, void*, void*); char *sub_140197fb0(void*); int sub_140509df0(void*);
int sub_140509f70(char *o) {
    char buf[0x210];
    int v;
    sub_1401ba4e0(buf, *(void**)(o + 0xf08), o + 0xf10);
    v = *(int*)(sub_140197fb0(buf) + 0xa68);
    return v / sub_140509df0(o);
}
