void sub_140c06bd0(void *);
void sub_140bffa90(void *);
void sub_140bf28f0(void *, int);

void sub_140bf36b0(char *p)
{
    sub_140c06bd0(*(void **)(p + 0x70));
    sub_140bffa90(p + 0x950);
    sub_140bf28f0(p, 0);
}
