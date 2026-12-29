extern int sub_140c7cd20(char *);
extern int sub_140c7cf40(char *);
int sub_140ca3420(char *p)
{
    char *obj = p + 0x10;
    if (!sub_140c7cd20(obj)) {
        int rc = sub_140c7cf40(obj + 0x10);
        if (!rc) {
            *(int *)(obj + 0x20) = -1;
            *(int *)(obj + 0x24) = rc;
        }
    }
    return 0;
}
