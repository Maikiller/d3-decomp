void sub_140af92b0(int, int, char *), sub_140af94e0(int, int, char *), sub_140af94e0(int, int, char *), sub_140b04570(char *, char *);
inline bool has(char *p, int i) {
    return (*(unsigned *)(p + 0x10) & (1u << (i % 32))) != 0;
}
void sub_140873550(char *p, char *out) {
    if (has(p, 0)) sub_140af92b0(1, *(int *)(p + 0x18), out);
    if (has(p, 1)) sub_140af94e0(2, *(int *)(p + 0x1c), out);
    if (has(p, 2)) sub_140af94e0(3, *(int *)(p + 0x20), out);
    if (has(p, 3)) sub_140af94e0(4, *(int *)(p + 0x24), out);
    char *q = *(char **)(p + 0x8);
    if (q && *(char **)(q + 0x8)) sub_140b04570(p + 0x8, out);
}
