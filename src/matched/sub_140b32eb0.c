extern "C" void sub_140175be0(void*);
struct Buf { void *p; __int64 size, capacity; ~Buf() { if (capacity >= 0) sub_140175be0(p); } };
typedef void (*Fn)(void*,int,int); struct S { __int64 key; Buf data; char rest[0x18]; Fn *f; char value; ~S(); };
S::~S(){ Fn fn = *f; fn(&value,0,0); }
