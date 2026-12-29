struct sub_14017b820 {
    sub_14017b820(void *, __int64);
    ~sub_14017b820();
    void *data;
};
struct Owner { sub_14017b820 sub_140ad7590(void *ctx, __int64 *s); };
sub_14017b820 Owner::sub_140ad7590(void *ctx, __int64 *s)
{
    return sub_14017b820((void *)s[0],s[1]);
}
