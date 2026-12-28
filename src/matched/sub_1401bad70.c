extern int enabled;
int *sub_140eab050(void);
void sub_1401bad70(void)
{
    int *out = sub_140eab050();
    *out = enabled = enabled != 1;
}
