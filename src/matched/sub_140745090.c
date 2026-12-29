int sub_1407f2ae0(void *);
int sub_140745020(int, int);
int sub_140745090(void *p, int value) {
    int id = sub_1407f2ae0(p);
    if (!sub_140745020(id, value)) id = -1;
    return id;
}
