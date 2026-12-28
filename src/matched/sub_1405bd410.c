typedef struct { char pad[8]; char x[0x118]; int pos; int end; bool open; } S;
int g(void*,void*,unsigned int,int,int);
int f(S *s, void *a, int n, char *done){ if(s->open){ int k=s->end; if(n<k) k=n; if(g(s->x,a,s->pos,k,0x85)){ s->pos+=k; if(s->pos==s->end) *done=1; return k; } } return -1; }
