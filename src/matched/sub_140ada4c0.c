// sub_140ada4c0
struct __declspec(code_seg(".x")) B { virtual ~B(); };
struct __declspec(code_seg(".x")) S : B { __declspec(code_seg(".text$mn")) virtual ~S(); };
S::~S()
{
}
