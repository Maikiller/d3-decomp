char *sub_140773c40(int);
int sub_1407d1390(int, int, void *, void *);
int sub_1407d1360(int id) {
    char *p = sub_140773c40(id);
    return sub_1407d1390(*(int *)(p + 4), id, *(void **)(p + 0x198), *(void **)(p + 0x1a0));
}
