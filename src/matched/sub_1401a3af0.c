extern int dirty;
void sub_1401a3af0(int *self, int x)
{
    int old = self[1];
    self[1] = x;
    if (x != old) dirty = 1;
}
