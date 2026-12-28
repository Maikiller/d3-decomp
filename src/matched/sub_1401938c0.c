typedef unsigned long long u64; typedef unsigned u32;
struct Node{ void* data; Node* prev; Node* next; };
void sub_140174030(void*, Node*);
void operator delete(void*, size_t);
struct D{ char d[12]; };
struct __declspec(code_seg("hlp")) List{ Node* head; Node* tail; int count; void* pool; ~List() noexcept(false);
 __forceinline void clear(){ while(count){ Node* n=head; head=n->next; if(!head) tail=0; else head->prev=0; count--; sub_140174030(pool,n); } } };
struct __declspec(code_seg("hlp")) PList:List{ __forceinline ~PList(){} };
struct A{ PList list; char pad[0x60-8-sizeof(PList)]; __declspec(code_seg("hlp")) A(); __declspec(code_seg("hlp")) __forceinline virtual ~A(){ for(Node* p=list.head;p;){ D* t=(D*)p->data; p=p->next; delete t; } list.clear(); } };
A::A(){}
