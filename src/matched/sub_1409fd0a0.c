int sub_1409fdae0(void*);
void sub_1409fd690(void*);
_Bool sub_1409fd0a0(char *p) {
    int n = sub_1409fdae0(p+0x250);
    if (!n) return 0;
    if (n!=1) return 1;
    sub_1409fd690(p);
    return 0;
}
