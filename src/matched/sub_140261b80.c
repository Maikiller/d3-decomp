extern int sub_1401c9660(int *, int *);

int * sub_140261b80(int *self, int *src)
{
    self[0] = src[0];
    self[1] = src[1];
    self[2] = src[2];
    self[3] = sub_1401c9660(self, src);
    return self;
}
