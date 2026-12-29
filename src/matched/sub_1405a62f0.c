void sub_1405a6640(void *, int);
void sub_1405a62f0(char *p) {
    char *items = p + 8;
    for (int i = 0; i < 4; ++i) {
        sub_1405a6640(*(void **)items, 0);
        items += 8;
    }
}
