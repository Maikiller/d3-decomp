typedef struct { void *a; void *p; } S;
int g(S*);
void h(void*);
void f(S *s){ if(!g(s)){ h(s->p); s->p=0; } }
