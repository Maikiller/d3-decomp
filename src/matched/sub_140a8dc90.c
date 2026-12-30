unsigned int sub_140aa0520(void *);
bool sub_140c15910(void *);
extern "C" bool sub_140a8dc90(char *p) {
    unsigned __int64 value = sub_140aa0520(p);
    if (value != *(unsigned __int64 *)(p+0x10) && sub_140c15910(p+8))
        *(unsigned __int64 *)(p+0x10) = value;
    return value == *(unsigned __int64 *)(p+0x10);
}
