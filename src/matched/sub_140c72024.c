extern void *sub_140c74392(void *, int, unsigned __int64);
extern void (*g_140fc19e8)(void *);
unsigned short sub_140c72024(void) {
    struct { char header[0x3c]; unsigned flags; unsigned short show; char rest[0x26]; } info;
    sub_140c74392(&info, 0, 0x68);
    g_140fc19e8(&info);
    return info.flags & 1 ? info.show : 10;
}
