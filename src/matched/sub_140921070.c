extern "C" void sub_1409adec0(void *);
extern "C" void *sub_140c15e70();
struct Root { Root() { sub_1409adec0(this); } ~Root(); }; struct Mid { Root r; }; struct Base { Mid m; char data[0xcf]; };
struct sub_140921070 : Base { int state; void *ptr; sub_140921070(); };
sub_140921070::sub_140921070() : state(0), ptr(sub_140c15e70()) {}
