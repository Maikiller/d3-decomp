extern int sub_140db9d10(char *, char *);

unsigned char sub_140251a90(char *self)
{
    return sub_140db9d10(self + 0x530, self + 0x398) && sub_140db9d10(self + 0x3b8, self + 0x398);
}
