extern int sub_1407543b0(void *);
extern int sub_14075f730(void *);

int sub_14075f700(char *p)
{
    int status = sub_1407543b0(p);
    if (!status)
        return status;
    return sub_14075f730(*(void **)(p + 0xb0));
}
