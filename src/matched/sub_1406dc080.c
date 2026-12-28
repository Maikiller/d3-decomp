/* flags: /O2 /TP /GS- /EHsc | target = the destructor/constructor of A, which is sub_1406dc080 */
struct M { M(); }; struct Z { char z; ~Z(); }; struct A { Z z; char pad[1407]; M m; A(); };
A::A(){}
