__declspec(noalias) __int64 sub_14010e1b0(void *, __int64 *);
extern int sub_140a76850(__int64, __int64);

int sub_140a7a470(char *p)
{
    __int64 tmp;
    return sub_140a76850(*(__int64 *)(p + 0x38), sub_14010e1b0(p + 0x40, &tmp));
}
