int sub_140b01e10(void **);
int sub_140790880(char *obj) {
    int size = 5 * *(int *)((char *)obj + 0x20);
    void **field = (void **)(obj + 8);
    if (*field && ((void **)*field)[1]) size += sub_140b01e10(field);
    *(int *)((char *)obj + 0x14) = size;
    return size;
}
