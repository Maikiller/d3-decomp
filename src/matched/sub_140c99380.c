typedef int (*Callback)(void *, unsigned, void *);
int sub_140c99380(char *p, unsigned __int64 value) {
    char *ops = *(char **)(p + 0xf0);
    if (ops && *(Callback *)(ops + 0x58)) {
        char **slot = (char **)(p + 0xb8);
        *slot = p;
        int r = (*(Callback *)(ops + 0x58))(slot, (unsigned)(value >> 32), p);
        if (r) return r;
    }
    return 0;
}
