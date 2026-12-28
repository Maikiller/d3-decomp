struct V { void *a, *b; unsigned __int64 cap : 63; unsigned __int64 flag : 1; };
extern void *sub_140175bf0(unsigned __int64 n, const char *f, int line);
extern const char s_19ceb0[];
void *sub_14019ceb0(struct V *v, unsigned __int64 n)
{
    unsigned __int64 c = v->cap + (v->cap >> 1);
    if (c < n) c = n;
    v->cap = c;
    return sub_140175bf0(c * 8, s_19ceb0, 0x34);
}
