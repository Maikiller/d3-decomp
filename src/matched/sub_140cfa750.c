extern "C" void sub_140d0cf50(void *, int &) noexcept;
struct H { void *p; int get() const { int v; sub_140d0cf50(p, v); return v; } };
extern "C" int sub_140cfa750(void *p) { H h = { p }; return h.get(); }
