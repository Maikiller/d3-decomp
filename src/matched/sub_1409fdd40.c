extern bool sub_1409fded0(char *), sub_1409fdee0(char *);
extern char sub_1409fdef0(char *);
bool sub_1409fdd40(char *p) {
    if (sub_1409fded0(p) || sub_1409fdee0(p)) return false;
    return sub_1409fdef0(p) == 0;
}
