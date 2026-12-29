typedef void (*Notify)(char *);

int sub_140d29210(char *p)
{
    char *q = *(char **)(p + 0x10);
    if (q)
        --*(int *)(q + 0x4);
    *(unsigned *)(p + 0x3c) = *(unsigned *)(p + 0x3c) & 0xfffdfe8f | 0x80;
    (*(Notify *)(*(char **)p + 0xc8))(p);
    return 0;
}
