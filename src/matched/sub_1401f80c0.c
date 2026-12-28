extern "C" void sub_1401f8c60(void *);
struct Value { ~Value() noexcept; };
Value::~Value() noexcept { sub_1401f8c60(this); }
