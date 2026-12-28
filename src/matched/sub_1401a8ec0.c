void sub_14017da10(void *);
void sub_1401a8ec0(char *self)
{
    sub_14017da10(self);
    *(unsigned short *)(self + 0x110) = (*(unsigned short *)(self + 0x110) & 255) + 0x7700;
}
