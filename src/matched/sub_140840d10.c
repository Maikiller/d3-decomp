extern unsigned sub_140841ce0(void *);
extern unsigned sub_140841c60(void *);

int sub_140840d10(void *p)
{
    if (sub_140841ce0(p) < 0x1a)
        return 1;
    return sub_140841c60(p) < 4 ? 2 : 0;
}
