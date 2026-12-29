int sub_140516670(char *);
typedef void (*Action)(char *, int);

void sub_14035a650(char *p)
{
    char *q = *(char **)(p + 0x88);
    if (sub_140516670(q))
        (*(Action *)(*(char **)q + 0x48))(q, 0);
}
