typedef struct{char p[0x10];int n;int pad;void*a[1];}S;
char f(S*s){long long i,n=s->n; if(n>0){i=0; do{if(!s->a[i]) return 0; i++;}while(i<n);} return 1;}
