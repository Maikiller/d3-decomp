extern float lower, upper;
void sub_1401a38e0(float *self, float x)
{
    if (x < lower) self[17] = lower;
    else self[17] = x < upper ? x : upper;
}
