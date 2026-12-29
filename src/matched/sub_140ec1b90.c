typedef unsigned __int64 Size;
extern "C" void *(*g_140fc2270)(Size);
extern "C" void sub_140c74374(void *, void *, Size);
unsigned char sub_140ec1b90(char *p, unsigned count) {
    Size size = (Size)count * 0x10;
    char *v = (*(char **)(p + 0x38) -= size);
    *(short *)(v - 2) = 4;
    Size *tag = (Size *)(v - 8);
    if (count) {
        void *data = size != 0 ? g_140fc2270(size) : 0;
        *(volatile Size *)tag = (*(volatile Size *)tag & 0xffff000000000000ULL) | (Size)data;
        sub_140c74374(data, v, size);
    } else {
        *tag &= 0xffff000000000000ULL;
    }
    *(unsigned *)(v - 0x10) = *(unsigned *)(v - 0xc) = count;
    return 1;
}
