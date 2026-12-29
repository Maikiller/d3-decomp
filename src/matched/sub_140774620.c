extern int sub_140775160(void*,void**,int,int);
extern int sub_140838820(void**);

int sub_140774620(void *p, int n)
{
    void *tmp;
    if (sub_140775160(p,&tmp,n,0)) return sub_140838820(&tmp);
    return -1;
}
