extern char g_140fc6ead;
extern void sub_140c1ad60(const char*,int,void*,int,const char*);

unsigned char sub_140bc76e0(void)
{
    sub_140c1ad60("tact",1,&g_140fc6ead,0,"Attempted to use lz4hc encoding without enabling.");
    return 5;
}
