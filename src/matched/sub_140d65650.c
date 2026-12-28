extern int sub_140d65430(void *);

int sub_140d65650(char *p) {
    int index = sub_140d65430(p);
    return (*(short **)(p + 0x28))[index];
}
