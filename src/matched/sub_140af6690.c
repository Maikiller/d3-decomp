extern "C" void *sub_140af6c80(void);
struct S { void sub_140af68d0(void *a, void *b) const; };
extern "C" void sub_140af68d0(void *, void *, void *);
inline void W(void *s, void *a, void *b) { sub_140af68d0(s, a, b); }
extern "C" void sub_140af6690(void *a, void *b) { W(sub_140af6c80(), a, b); }
