extern int sub_140c492b0(void *, void *);
unsigned char sub_140c40f00(char *a, char *b) {
    if (*(unsigned char *)(a + 0x24) == *(unsigned char *)(b + 0x24) && *(int *)(a + 0x20) == *(int *)(b + 0x20) &&
           sub_140c492b0(*(void * *)(a + 0x10), *(void * *)(b + 0x10))) return 1;
    return 0;
}
