extern void *sub_140a1ec30(void *, int, void **);
unsigned char sub_140edafd0(void **p)
{
    void *end;
    p[1] = sub_140a1ec30(*p,0,&end);
    return p[1] || !end;
}
