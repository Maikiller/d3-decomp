typedef unsigned long long u64;
#define X extern "C"
struct Node{ void* data; Node* prev; Node* next; };
void sub_140174030(void*, Node*);
struct M{ char d[8]; ~M() noexcept(false); };
struct E{ __forceinline ~E(){} };
struct List { Node* head; Node* tail; int count; void* pool; M m; ~List() noexcept; };
List::~List() noexcept {
  while(count){ Node* n=head; head=n->next; if(!head) tail=0; else head->prev=0; count--; sub_140174030(pool,n); }
}
