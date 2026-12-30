extern char * sub_1405db500(char *);
extern void sub_1406329c0(char *,char *), sub_1405729d0(char *);
void sub_140572f60(char * p, int status, char * arg) {
    if (!status) {
        char * q = sub_1405db500(p);
        if (q) sub_1406329c0(q,arg);
    }
    sub_1405729d0(p);
}
