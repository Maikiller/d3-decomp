#pragma code_seg(".aux")
struct V { virtual ~V(); };
struct I : virtual V { long long g; __forceinline virtual ~I() {} };
struct O : virtual V { __forceinline virtual ~O() {} };
struct S : I, O { virtual ~S(); };
#pragma code_seg()
S::~S() {}
