extern int sub_140c783d0(char *,char *);
int sub_140c74560(char * p, int *out) {
    char value;
    if (!p) return 0x1f;
    int status = sub_140c783d0(p,&value);
    if (out) *out = value != 0;
    return status;
}
