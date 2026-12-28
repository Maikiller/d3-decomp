extern void sub_14010fb50(void *, __int64, __int64 *);

int sub_1401f4730(void *p, int key)
{
    __int64 value = 0;
    sub_14010fb50(p, key, &value);
    return (int)value;
}
