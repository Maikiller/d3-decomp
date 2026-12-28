struct Member { Member(double); ~Member(); };
extern "C" void sub_140b1cbd0(Member *, double);
inline Member::Member(double value) { sub_140b1cbd0(this, value); }
struct Result : Member { Result(double x) : Member(x) {} ~Result(); };
struct Factory { Result sub_140ad7550(double); };
Result Factory::sub_140ad7550(double value) { return Result(value); }
