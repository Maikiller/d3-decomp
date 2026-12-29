int sub_1409fcff0(void *, char *);

int sub_1409fc9a0(void *p)
{
    char done = 0;
    int result;
    while (!(result = sub_1409fcff0(p, &done)) && !done) {
    }
    return result;
}
