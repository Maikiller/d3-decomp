extern void sub_140175be0(void *);

void sub_140eb6490(int *p)
{
    switch (*p) {
    case 8:
    case 9:
        if (*(__int64 *)((char *)p + 0x18) >= 0)
            sub_140175be0(*(void **)((char *)p + 0x8));
        break;
    }
    *p = 0;
}
