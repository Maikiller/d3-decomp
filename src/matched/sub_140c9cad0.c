typedef struct { char p[0x38]; short w,h; int pad; float *d; char p4[8]; float *d2; char p2[0x10]; float s; int z; char p3[0x10]; float o; } T;
__forceinline int cnt(T*t){ return t->w*t->h; }
int f(T *t){ if(t->d){ for(int i=0;i<cnt(t);++i) t->d2[i]=t->d[i]*t->s; } t->o=t->s; t->z=0; return 0; }
