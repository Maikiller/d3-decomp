static __inline int cmpf(float a, float b) { return (a > b) - (a < b); }
int f(float **a, float **b) { return cmpf(**b, **a); }
