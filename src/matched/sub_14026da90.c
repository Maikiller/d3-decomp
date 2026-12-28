extern void sub_140273c00(int *);

unsigned char sub_14026da90(int *self)
{
    int tmp[4];
    sub_140273c00(tmp);
    return self[0] != tmp[0] || self[1] != tmp[1] || self[2] != tmp[2] || self[3] != tmp[3];
}
