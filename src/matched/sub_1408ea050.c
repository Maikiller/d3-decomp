extern "C" char sub_14071e310(void *);
extern "C" bool sub_1408ea050(char *p)
{
    if (!sub_14071e310(p + 0x18)) return false;
    if (!sub_14071e310(p + 0x30)) return false;
    if (!sub_14071e310(p + 0x48)) return false;
    return sub_14071e310(p + 0x60) != 0;
}
