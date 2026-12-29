extern "C" int sub_14073aa60(void *);
extern "C" int sub_1407348c0(void *);
extern "C" int sub_14073a980(char *p)
{
    if (sub_14073aa60(p))
        return sub_1407348c0(p + 0x94) != 0;
    return 0;
}
