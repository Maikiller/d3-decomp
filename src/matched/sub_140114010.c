void*memset(void*,int,unsigned long long);
char*f(char*a,char*b){memset(a,0,b-a); return b;}
