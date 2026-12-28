extern "C" char sub_14071e310(void *);
extern "C" bool sub_14099f260(char *p)
{
    if (!sub_14071e310(p + 0x20)) return false;
    if (!sub_14071e310(p + 0x38)) return false;
    if (!sub_14071e310(p + 0x50)) return false;
    return sub_14071e310(p + 0x68) != 0;
}
