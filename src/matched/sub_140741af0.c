void *sub_14073f240(void);
void *sub_14073f600(void *);
int sub_140741af0(void) {
    int count = 0;
    for (void *p = sub_14073f240(); p; p = sub_14073f600(p))
        ++count;
    return count;
}
