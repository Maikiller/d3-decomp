unsigned char sub_140bd7840(void *);
void sub_140bbb810(void *);
unsigned char sub_140bbbcd0(char *p) {
    unsigned char result = sub_140bd7840(p + 0xb8);
    sub_140bbb810(p);
    return result;
}
