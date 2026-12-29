typedef unsigned __int64 u64;
extern "C" void sub_140175be0(void *);
struct Obj { virtual ~Obj(); };
struct Holder { Obj *obj; ~Holder() { delete obj; } };
struct Value { u64 key; Holder h; ~Value() {} };
struct Node { Node *next; Value value; };
struct Table { u64 size; Node **buckets; u64 count; };
struct Ptr { Node *p; Ptr(Node *const &n):p(n){} ~Ptr(){ __assume(!p); if(p) sub_140175be0(p); } };
extern "C" void sub_14029ade0(Table *t){ if(t->buckets){ for(u64 i=0;i<t->size;i++){ Ptr n(t->buckets[i]); while(n.p){ Node *next=n.p->next; n.p->value.~Value(); sub_140175be0(n.p); n.p=next; } t->buckets[i]=0; } } t->count=0; }
