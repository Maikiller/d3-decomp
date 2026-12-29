extern char *sub_140174cd0(unsigned);
extern char g_140fce488[];
extern void sub_14010fb00(void *,char *,int);
void sub_14017d3b0(char *p,unsigned i)
{
    sub_14010fb00(p+0x850c,i>2 ? sub_140174cd0(i) : g_140fce488,0x80);
}
