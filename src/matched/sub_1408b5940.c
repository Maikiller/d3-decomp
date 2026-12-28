extern "C" {
bool sub_14071e310(void *);
bool sub_1408b5940(char *p)
{
    if (sub_14071e310(p + 0x18) && sub_14071e310(p + 0x30))
        return true;
    return false;
}
}
