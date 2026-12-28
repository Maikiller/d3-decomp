extern int sub_14016a9e0(int *);
int sub_14016a7d0(int *p)
{
    while (p[4] != p[2]) {
        int error = sub_14016a9e0(p);
        if (error) return error;
    }
    return 0;
}
