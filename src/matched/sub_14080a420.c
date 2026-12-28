int sub_14071df70(void);
int sub_14080a420(int *p)
{
    switch (*p) {
    case 2:
        return 1;
    default:
        if (sub_14071df70())
            return 1;
    }
    return 0;
}
