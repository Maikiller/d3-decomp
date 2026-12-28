extern int dirty;
void sub_1401a3930(int *self, int x)
{
    if (x < 0) x = 0;
    else if (x > 4) x = 4;
    int old = self[0];
    self[0] = x;
    if (x != old) dirty = 1;
}
