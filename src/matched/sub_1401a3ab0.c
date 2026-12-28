extern int dirty;
void sub_1401a3ab0(int *self, int x)
{
    int changed = x != self[3];
    self[3] = x;
    if (changed) dirty = 1;
}
