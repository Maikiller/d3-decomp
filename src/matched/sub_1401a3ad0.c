extern int dirty;
void sub_1401a3ad0(int *__restrict self, int x)
{
    if (x != self[8]) dirty = 1;
    self[8] = x;
}
