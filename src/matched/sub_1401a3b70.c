extern int dirty;
void sub_1401a3b70(int *self, int x)
{
    int old = self[10];
    self[10] = x;
    if (x != old) dirty = 1;
}
