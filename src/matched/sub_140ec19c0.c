extern "C" void sub_140ec1b20(void *);
extern "C" void sub_1401ff7f0(void *);
extern "C" void sub_140ec1690(void *);
struct Base { char data[0x2c0]; ~Base() { sub_140ec1690(this); } };
struct Field { ~Field() { sub_1401ff7f0(this); } };
struct Member { Field field; ~Member() {} };
struct Object : Base {
    Member member;
    ~Object() { sub_140ec1b20(this); }
};
void sub_140ec19c0(Object *p) { p->~Object(); }
