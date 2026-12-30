int sub_1403c6130(void *,int,int,int,float,int);
int sub_1403c4af0(void *,int);
int sub_1403c4c60(void *p,int a,int b,int c,int d) {
    int result = sub_1403c6130(p,a,b,c,-1.0f,d);
    if (result == -1) return result;
    return sub_1403c4af0(p,result);
}
