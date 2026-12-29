extern void sub_140c74374(void *, void *, unsigned);
void sub_140bb53f0(char *p, unsigned len, void *out) {
    sub_140c74374(out, *(void **)(p + 0x10), len);
    *(char **)(p + 0x10) += len;
}
