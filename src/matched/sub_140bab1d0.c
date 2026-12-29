extern float sub_140bab1a0(void *);

float sub_140bab1d0(void *p, float low, float high)
{
    return sub_140bab1a0(p) * (high - low) + low;
}
