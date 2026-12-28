struct N { void* a; void* prev; N* next; }; struct L { N* head; N* tail; int count; void* al; };
extern "C" void sub_140174030(void*, void*);
struct sub_1401bed90 : L { ~sub_1401bed90(); __forceinline void pop() { N* n = head; N* x = n->next; head = x; if (!x) tail = 0; else x->prev = 0; --count; sub_140174030(al, n); } };
sub_1401bed90::~sub_1401bed90() { while (count) pop(); }
