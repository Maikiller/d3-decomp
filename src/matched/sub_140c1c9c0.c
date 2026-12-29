extern int sub_140c1c940(void *, void *, void *, void *, char *, int);

int sub_140c1c9c0(void * a, void * b, void * c, void * d, int flags, char *end)
{
    int result = sub_140c1c940(a, b, c, d, end, -1);
    return *end ? -1 : result;
}
