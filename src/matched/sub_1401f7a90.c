extern void sub_1401b3ff0(unsigned *, int, int);

float sub_1401f7a90(int *p)
{
    unsigned rect[4];
    sub_1401b3ff0(rect, p[0], p[1]);
    return (float)(rect[2] - rect[0]) / (float)(rect[3] - rect[1]);
}
