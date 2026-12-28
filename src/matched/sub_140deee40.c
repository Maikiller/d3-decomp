void sub_14092f390(void*); void sub_14092f430(void*) noexcept; void sub_1408fd500(void*, void*); void sub_140deed70(void*, void*, void*);
struct T{ char c[0x28]; T(){ sub_14092f390(this); } ~T(){ sub_14092f430(this); } };
void sub_140deee40(void* a, void* b, void* c){ T t; sub_1408fd500(b,&t); sub_140deed70(a,&t,c); }
