void *sub_1401c96b0(void *);
int sub_1406ee570(void *);
int sub_140737c10(int);
int sub_1403ae940(char *p) {
    if (sub_1406ee570(sub_1401c96b0(p)) == 4) return 0;
    return sub_140737c10(*(int *)(p + 0x8c));
}
