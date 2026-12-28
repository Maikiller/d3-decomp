extern int sub_140736ff0(void *);
extern int sub_140773970(int, void *);

int sub_1407378d0(void *p) {
    int id = sub_140736ff0(p);
    return id != -1 ? sub_140773970(id, p) : 0;
}
