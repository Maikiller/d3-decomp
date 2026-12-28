extern void sub_1404b5ee0(char *);
extern void * sub_14017dce0(char *);
extern void sub_1402a5e20(void *, int, __int64 *);
extern void sub_14017db80(char *);

void sub_14027f910(void)
{
    char tmp[56];
    __int64 output;
    sub_1404b5ee0(tmp);
    output = 0;
    sub_1402a5e20(sub_14017dce0(tmp), 1, &output);
    sub_14017db80(tmp);
}
