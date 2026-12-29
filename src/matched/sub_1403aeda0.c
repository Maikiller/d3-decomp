int sub_1404a6b00(int, char *);
int sub_1403aeda0(char *p, unsigned char i) {
    int n = sub_1404a6b00(*(int *)(p + 0x14), p + (0x94 + (unsigned __int64)i * 0x44));
    if (n == -1) n = 0;
    return n;
}
