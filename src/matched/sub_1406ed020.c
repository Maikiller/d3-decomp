extern "C" int sub_1406ecf80(void);
extern "C" int sub_1406ed020(void) {
    int x = sub_1406ecf80();
    if (x == 3 || x == 4) return 1;
    return x == 5;
}
