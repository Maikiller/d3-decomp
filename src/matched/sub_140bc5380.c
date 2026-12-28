void g(void*);
struct __declspec(code_seg(".x")) S { __declspec(code_seg(".text$mn")) virtual ~S(); };
S::~S()
{
    g(this);
}
