#pragma code_seg(".aux")
struct Z{__forceinline ~Z(){}};
struct B:Z{virtual void v(); void*a; __forceinline B(void*x):a(x){} ~B();};
#pragma code_seg()
struct S:B{void*b,*c,*d,*e; virtual void v(); S(void*x,void*y,void*z,void*w,void*u);};
S::S(void*x,void*y,void*z,void*w,void*u):B(x),b(y),c(z),d(w),e(u){}
