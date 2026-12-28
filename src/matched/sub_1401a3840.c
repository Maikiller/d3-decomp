extern int dirty;
void sub_1401a3840(int *self, int x)
{
    if (x != self[6]) {
        self[6] = x;
        dirty = 1;
    } else {
        self[6] = x;
    }
}
