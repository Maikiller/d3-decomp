struct B { char p[0xc]; unsigned fl; int x10; int x14; int x18; int x1c; void *x20; };
void sub_140175490(void *, int);
void *sub_1401757a0(int, int, int, int);
void sub_1401b9ff0(void *, void *);
void sub_1401b9f90(void *a, B *b)
{
    sub_140175490(b, 0x128);
    b->fl |= 0x20;
    b->x14 = 1;
    b->x1c = 0x238;
    b->x20 = sub_1401757a0(0x238, 4, 0, 0);
    sub_1401b9ff0(a, b->x20);
}
