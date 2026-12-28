struct O; struct VT { void* a; void* b; void (*rel)(struct O*); };
struct O { struct VT* vt; };
void D(void*,int);
void f(void* u, char* s){ struct O* o=*(struct O**)(s+0x690); if(o) o->vt->rel(o); *(void* volatile*)(s+0x690)=0; D(*(void* volatile*)(s+0x110),0); *(void* volatile*)(s+0x110)=0; D(*(void* volatile*)(s+0x120),0); *(void* volatile*)(s+0x120)=0; }
