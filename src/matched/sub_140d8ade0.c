extern void sub_140d722e0(char *, char *);
void sub_140d8ade0(char *p) {
    *(char * *)(p + 0x18) = 0;
    *(char * *)(p + 0x28) = 0;
    *(char * *)(p + 0x30) = 0;
    sub_140d722e0(*(char **)p, *(char * *)(p + 0x38));
    *(char * *)(p + 0x38) = 0;
}
