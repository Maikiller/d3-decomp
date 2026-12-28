__declspec(noalias) void sub_140b741b0(void *, char *, int);
extern void sub_140bfc380(void *, void *, int);

void sub_140bf5cd0(char *p, void *q, int n)
{
    char enabled = 1;
    sub_140b741b0(p + 0xee, &enabled, 0);
    sub_140bfc380(p + 0x38, q, n);
}
