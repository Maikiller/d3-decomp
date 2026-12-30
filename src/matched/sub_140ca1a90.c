extern char g_141195388[];
int sub_14012a720(char *,const char *,...);
int sub_140ca1a90(char **p,int index,float *out,char *s) {
    if (!index) *out = *(float *)(*p+0x22c);
    if (s) sub_14012a720(s,g_141195388,*out);
    return 0;
}
