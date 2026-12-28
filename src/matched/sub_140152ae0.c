bool f(unsigned *a, unsigned *b) {
    unsigned n = b[0] + b[1];
    return n == ((unsigned **)a)[1][4] || n % a[8] == 0;
}
