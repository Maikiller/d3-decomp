extern void *sub_14073ee90(int);
void *sub_140743800(char *p) {
    void *v = sub_14073ee90(*(int *)(p + 0xb318));
    if (v) return v;
    return sub_14073ee90(*(int *)(p + 0xb320));
}
