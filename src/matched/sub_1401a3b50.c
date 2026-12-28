extern int dirty;
void sub_1401a3b50(int *self, int x)
{
    int old = self[11];
    self[11] = x;
    if (x != old) dirty = 1;
}
