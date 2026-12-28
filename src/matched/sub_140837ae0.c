typedef struct{int w,h;}G;
int sub_140837ae0(G*g,int x,int y){ if(x>=0&&y>=0&&x<g->w&&y<g->h) return g->w*y+x; return -1; }
