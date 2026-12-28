extern int * g_1416f5250;

void sub_140273c60(int *self, int value, int offset, int length)
{
    int start = g_1416f5250[21] + offset;
    self[0] = value;
    self[1] = start;
    self[2] = start + length;
}
