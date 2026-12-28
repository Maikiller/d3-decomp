// flags: /O2 /GS- /TP
extern "C" {
struct S{ void* a; void* b; void* c; void*(*f)(); }; extern S* g; void* sub_140ead220(){ S* p=g; if(p->f){ void* r=p->f(); if(r) return r; } return p->b; }
}
