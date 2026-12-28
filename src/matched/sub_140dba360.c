typedef struct{int a,b,n,pos;}S;
int sub_140dba360(S*s,int d){int n=s->n;if(n>=0){int p=d+s->pos;if(p<=n){s->pos=p;return 0;}}return -1;}
