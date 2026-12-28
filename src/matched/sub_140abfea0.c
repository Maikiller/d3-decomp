typedef unsigned __int64 u64;
typedef __int64 i64;
typedef unsigned int u32;
typedef unsigned char u8;
void sub_140abfea0(char *p, u64 v)
{
    double avg;
    ++*(u64 *)(p + 0xd0);
    avg = *(double *)(p + 0xd8);
    *(double *)(p + 0xd8) = ((double)v - avg) / (double)*(u64 *)(p + 0xd0) + avg;
}
