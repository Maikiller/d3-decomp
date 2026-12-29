void sub_140113400(void *);
void sub_1408c9a10(char *);

int sub_1408c9be0(char *p) {
    if (!(*(int *)(p + 0x10) & 2)) {
        sub_140113400(*(void **)(p + 0x118));
        sub_1408c9a10(p);
    }
    return *(int *)(p + 0x10) & 2;
}
