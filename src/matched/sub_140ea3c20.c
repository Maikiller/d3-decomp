extern void sub_140ea6810(void *), sub_140ea6b50(void *), sub_140ea6e50(void *);
void sub_140ea3c20(char *p) {
    sub_140ea6810(p);
    if (*(int *)(p + 0x118)) sub_140ea6b50(p);
    else sub_140ea6e50(p);
}
