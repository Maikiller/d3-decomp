extern void sub_140c15900(void *);

void sub_140bfe560(char **p) {
    __int64 offset = 0;
    __int64 count = 0x10;
    do {
        sub_140c15900(*p + 0x930 + offset);
        offset += 0x8;
    } while (--count);
}
