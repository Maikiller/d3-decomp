extern void *f(int, const char *, int, int);
extern __declspec(noreturn) void h(int);
extern const char g[];
void s(void) { f(0, g, 0x70, 1); h(1); }
