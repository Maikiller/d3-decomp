extern void sub_140c70d6c(void *, char *, void *);

int sub_140c70d4c(void *unused, void *p, void *context, char *item) {
    sub_140c70d6c(p, item, *(void **)(item + 0x38));
    return 1;
}
