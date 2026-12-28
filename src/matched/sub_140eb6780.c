extern "C" void sub_140eb6490(void*, void*);
extern "C" int* sub_140eb6780(int* s, void* x) { sub_140eb6490(s, x); *(void**)((char*)s + 8) = x; *s = 3; return s; }
