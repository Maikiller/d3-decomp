extern char D[]; typedef struct{char p[16];void*x;}S; void*f(S*s){void*r=D; if(s) r=s->x; return r;} /* sub_140126db0 */
