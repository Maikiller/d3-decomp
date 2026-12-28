/* 0x140786dd0: ctor with a hierarchy of 3 vtables + member at +8 */
#define X __declspec(code_seg(".x"))
struct X B1 { __forceinline B1(){} virtual ~B1(); };
struct X B2 : B1 { __forceinline B2(){} virtual ~B2(); };
struct M { M(); ~M(); int x; };
struct X D : B2 { M m; __declspec(code_seg(".text$mn")) D(); void init(); virtual ~D(); };
D::D() { init(); }
