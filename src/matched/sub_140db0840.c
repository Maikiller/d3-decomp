typedef struct{char p[0x18];char*d;char f;}S;
int sub_140db0840(S*s,char**pp,char*end,char flag){char*p=*pp;char*d=s->d;char*q=p+5;
 if(q>end)return 6;d[0]=p[0];d[1]=p[1];d[2]=p[2];d[3]=p[3];d[4]=p[4];
 if(flag){char*r=q+3;if(r>end)return 6;d[5]=q[0];d[6]=q[1];d[7]=q[2];q=r;}
 s->f=1;*pp=q;return 0;}
