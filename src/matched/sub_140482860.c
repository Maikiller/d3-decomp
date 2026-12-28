#pragma code_seg(".x")
struct N { N *next; };
struct It { N *cur; N **bucket; N **end; };
__forceinline void adv(It *i) { if (i->cur) i->cur = i->cur->next; if (!i->cur) { while (++i->bucket < i->end) { i->cur = *i->bucket; if (i->cur) break; } } }
#pragma code_seg()
unsigned __int64 f(It *a, It *b) { unsigned __int64 n = 0; N *e = b->cur; while (a->cur != e) { ++n; adv(a); } return n; }
