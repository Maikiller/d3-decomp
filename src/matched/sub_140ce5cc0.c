extern int sub_140d0cf50(char *, unsigned *);
int sub_140ce5cc0(void *unused, unsigned __int64 *out, char *p) {
    unsigned value;
    if (!sub_140d0cf50(*(char * *)(p + 0x190), &value)) {
        *out = value;
        return 0;
    }
    return 1;
}
