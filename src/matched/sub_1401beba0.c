typedef int (*Method)(void *);
int sub_1401beba0(char *p) {
    if ((*(Method **)p)[7](p) == -1) return -1;
    return *(*(unsigned char **)(p + 0x10))++;
}
