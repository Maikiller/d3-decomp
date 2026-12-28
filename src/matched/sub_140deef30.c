void sub_14092f390(void*); void sub_14092f430(void*) noexcept; void sub_1408fd2b0(void*, void*); void sub_140deefa0(void*, void*, void*);
struct T{ char c[0x28]; T(){ sub_14092f390(this); } ~T(){ sub_14092f430(this); } };
void sub_140deef30(void* a, void* b, void* c){ T t; sub_1408fd2b0(b,&t); sub_140deefa0(a,&t,c); }
