extern "C" void sub_1401ff7f0(void *);
#pragma code_seg(".aux")
struct Part { char data[0x20]; __forceinline ~Part() noexcept(false) { sub_1401ff7f0(this); } };
struct Member : Part { __forceinline ~Member() noexcept(false) {} };
struct Object { Member a,b,c; ~Object() noexcept(false); };
#pragma code_seg()
Object::~Object() noexcept(false) {} // sub_1408c7d40
