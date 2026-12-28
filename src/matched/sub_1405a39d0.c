/* flags: /O2 /TP /GS- /EHsc | target = the destructor/constructor of A, which is sub_1405a39d0 */
struct M { M(); }; struct Z { char z; ~Z(); }; struct A { Z z; char pad[519]; M m; A(); };
A::A(){}
