unsigned f(char **a) {
    unsigned bytes = (unsigned)(a[1] - a[0]) & ~3u;
    unsigned extra = a[14] ? (*(unsigned *)(a[14] + 8) + 7) >> 3 : 0;
    return bytes + 76 + ((*(unsigned *)(a[13] + 8) + 7) >> 3) + extra;
}
