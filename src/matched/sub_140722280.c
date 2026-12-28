extern "C" {
bool sub_14071e310(void *);
bool sub_140722280(char *p)
{
    if (sub_14071e310(p + 0x58) && sub_14071e310(p + 0x78))
        return true;
    return false;
}
}
