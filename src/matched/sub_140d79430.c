void sub_140d83410(void *);
void sub_140d79430(char *p) {
    if (*(unsigned char *)(p + 0x190)) sub_140d83410(p);
    *(unsigned char *)(p + 0x80) = 0;
}
