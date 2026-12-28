extern int dirty;
void sub_1401a3b10(int *self, int x)
{
    int old = self[0];
    self[0] = x;
    if (x != old) dirty = 1;
}
