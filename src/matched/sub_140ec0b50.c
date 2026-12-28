struct MS { const char *src, *begin, *end;
  char Peek() const { return src == end ? '\0' : *src; }
  char Take() { return src == end ? '\0' : *src++; } };
struct W { MS *is; char Peek() const { return is->Peek(); } char Take() { return is->Take(); } };
static __forceinline bool isws(char c) { return c == ' ' || c == '\n' || c == '\r' || c == '\t'; }
extern "C" void sub_140ec0b50(W &s) { while (isws(s.Peek())) s.Take(); }
