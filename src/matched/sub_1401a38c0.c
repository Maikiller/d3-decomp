extern int dirty;
void sub_1401a38c0(int *__restrict self, int x)
{
    if (self[1] != x) dirty = 1;
    self[1] = x;
}
