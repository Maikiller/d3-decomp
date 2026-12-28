extern void sub_1401c9790(int *);
extern float g_140fe8944;

float sub_1401e2ca0(void)
{
    int rect[4];
    sub_1401c9790(rect);
    int h = rect[3] - rect[1];
    return (float)(h > 1 ? h : 1) * g_140fe8944;
}
