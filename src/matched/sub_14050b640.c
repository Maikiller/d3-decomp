int G(void *s);
void H(void *s);
int sub_14050b640(unsigned char *self)
{
    int r = G(self);
    if ((self[0x18] & 4) && !r)
        H(self);
    return r;
}
