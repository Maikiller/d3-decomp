extern void sub_140500c40(void*,void*);
extern float sub_140eabfa0(void*);

float sub_140500d10(char *p)
{
    __int64 tmp[2];
    sub_140500c40(p,tmp);
    float x = sub_140eabfa0(tmp) - *(float *)(p+0x508);
    return x > 0 ? x : 0;
}
