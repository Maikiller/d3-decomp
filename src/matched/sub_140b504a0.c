typedef struct { unsigned len; unsigned pad0; unsigned __int64 str; } S;
const char *sub_140b504a0(S *s)
{
    if (*(unsigned short *)((char *)s + 0xe) & 0x1000) return (const char *)s;
    return (const char *)(s->str & 0x0000ffffffffffffULL);
}
