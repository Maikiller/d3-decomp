typedef unsigned __int64 Size;
extern void *sub_140c74374(void *, const void *, Size);
Size sub_1409fc1e0(char *p,Size n,void *dst,Size count,Size pos)
{
    Size len = n-pos;
    if (count<len) len=count;
    if (len) sub_140c74374(dst,p+pos,len);
    return len;
}
