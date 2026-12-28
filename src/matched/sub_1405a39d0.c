/* flags: /O2 /TP /GS- /EHsc | alvo = o destrutor/construtor A (renomear simbolo p/ sub_1405a39d0) */
struct M { M(); }; struct Z { char z; ~Z(); }; struct A { Z z; char pad[519]; M m; A(); };
A::A(){}
