extern int sub_140d0c630(void *,char *,int,int,int *);
int sub_140d0bec0(void *p,char *out)
{
    char value;
    int n;
    int result = sub_140d0c630(p,&value,1,1,&n);
    if (out) *out=value;
    return result;
}
