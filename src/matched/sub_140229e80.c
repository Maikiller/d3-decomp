void F1(char *o, float *p);
int F2(char *p);
char *F3(char *p);
float *sub_140229e80(char *o, float *p)
{
    F1(o, p);
    if (F2(o + 0xd50) && *(int *)(o + 0xd2c)) *p = *(float *)(F3(o + 0xd50) + 0x504) + *p;
    return p;
}
