extern int dirty;
void sub_1401a3b30(int *self, int x)
{
    int old = self[2];
    self[2] = x;
    if (x != old) dirty = 1;
}
