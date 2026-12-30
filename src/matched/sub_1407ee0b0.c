unsigned sub_1407ee0a0(char *);
unsigned sub_1407ee0b0(char * p, unsigned n) {
    unsigned divisor = sub_1407ee0a0(p);
    if (!divisor) return -1;
    if (!n) return 0;
    return (n - 1) % divisor + 1;
}
