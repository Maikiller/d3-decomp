typedef unsigned short (*Method)(void *);
unsigned short sub_140920b90(Method **p) {
    return (*p)[0x40 / sizeof(Method)](p) + 2;
}
