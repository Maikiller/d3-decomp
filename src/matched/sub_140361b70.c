int sub_14073a830(char *, char *), sub_140737a20(char *);
int sub_140361b70(char * p, char * q) {
    return ((*(unsigned char *)(q + 0x244) & 4) || !sub_14073a830(p, q)) && !sub_140737a20(p);
}
