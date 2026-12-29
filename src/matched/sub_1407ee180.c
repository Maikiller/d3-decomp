extern char *sub_1408c4ce0(void *);
void *sub_1407ee180(char *p) {
    char *v = sub_1408c4ce0(*(void **)(p + 0xd8));
    if (v) {
        void **q = *(void ***)(v + 0xa8);
        if (q) return *q;
    }
    return 0;
}
