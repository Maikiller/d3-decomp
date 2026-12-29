extern void sub_14052b180(char *, void *, void *);
void sub_1407ec890(char *p, void *key) {
    char *out[4];
    sub_14052b180(p + 0x10, out, key);
    if (*out) *(int *)(*out + 0x18) = 0;
}
