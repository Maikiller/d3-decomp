struct O; struct VT { void* a; void* b; void (*rel)(struct O*); void* c[0x10]; void (*init)(struct O*); };
struct O { struct VT* vt; };
void F(void*); void G(void*);
int f(struct O* c){ char* s=(char*)c; struct O* o; void* p; c->vt->init(c); F(*(void**)(s+0x1200));
 o=*(struct O**)(s+0x4c0); if(o) o->vt->rel(o); *(void* volatile*)(s+0x4c0)=0;
 p=*(void* volatile*)(s+0x1260); if(p){ G(p); *(void**)(s+0x1260)=0; } return 1; }
