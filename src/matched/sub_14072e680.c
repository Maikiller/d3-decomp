struct D { ~D(); };
#pragma code_seg(".x")
struct B { void * volatile a; void * volatile b; __forceinline B() { a = 0; b = 0; } };
#pragma code_seg()
struct sub_14072e680 : D { B x; void *c, *d; sub_14072e680(); };
sub_14072e680::sub_14072e680() { x.a = 0; x.b = 0; c = 0; d = 0; }
