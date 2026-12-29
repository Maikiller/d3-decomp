extern char* sub_140580c30(void*);

int sub_140580cd0(void *p)
{
    char *q = sub_140580c30(p);
    if (q && *(void * *)((char *)q + 0x18)) return (*(int (**)(void *))(q+0x18))(p);
    return 1;
}
