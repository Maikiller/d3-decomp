extern int g1;
extern char g2;
extern void F(__int64*,int,int);
void f(int a){
  if(g1!=0xff){
    if(!(a&(1<<g1))){ __int64 v=0x19; F(&v,0,0); g2=0; }
    g1=0xff;
  }
}
