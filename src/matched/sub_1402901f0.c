extern void sub_1402901b0(int);

void sub_1402901f0(int *self)
{
    for (int i = 0;
    i < 11;
    ++i)
        if (!self[i])
            sub_1402901b0(i);
}
