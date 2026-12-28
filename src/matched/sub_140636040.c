extern int sub_140170f40(int,int,int);
extern void sub_140170df0(int,int,int,char *,...);
extern char g_141072d68[];
void sub_140636040(void *p,int *v) {
    int error = *v;
    if (error && sub_140170f40(3,3,0)) sub_140170df0(3,3,0,g_141072d68,error);
}
