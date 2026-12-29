extern int sub_140769910(void *, unsigned, unsigned);
int sub_140769d00(void *p, unsigned mode, unsigned id) {
    if (mode >= 1 && mode <= 3) {
        if (id >= 0x15 && id <= 0x22) {
            if (id != 0x17 || sub_140769910(p, mode, id)) return 1;
        }
        return 0;
    }
    return 1;
}
