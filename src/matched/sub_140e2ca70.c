typedef unsigned __int64 size_t;
void mfree(void*, size_t); void mfree(void*);
#pragma code_seg(".text$zz")
struct Node { Node* l; Node* p; };
struct TB { Node* head; __forceinline ~TB() throw() { mfree(head, 0x60); } };
struct Tree : TB { void erase(Tree*, Node*) throw();
  __forceinline ~Tree(){ erase(this, head->p); } };
struct M2 { ~M2(); char p[0x18]; };
struct Str { void* ptr; char buf[0x410 - 8]; __forceinline ~Str(){ if (ptr != buf) mfree(ptr); } };
struct Base { virtual __forceinline ~Base(){} };
struct D : Base { char p0[8]; Str s; M2 m; Tree t; virtual ~D(); };
#pragma code_seg()
D::~D(){}
