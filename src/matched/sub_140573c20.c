extern __int64 sub_140c15e90(void *a);

__int64 *sub_140573c20(void *a, __int64 *out)
{
    *out = sub_140c15e90(a) / 1000;
    return out;
}
