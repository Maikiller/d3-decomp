extern "C" int sub_14017d780(int);
template<class T> __forceinline const T &mx(const T &a, const T &b) { return a < b ? b : a; }
#define END *(int *)self = *(int *)(self + 0x18) - 1;
struct T { void **data; void sub_1403b6090(int); };

extern "C" void sub_1403b6340(char *self, int count) { int n = mx(sub_14017d780(count), 2); T *heap = (T *)(self + 0x10); heap->sub_1403b6090(n); for (int i = 0; i < n; i++) heap->data[i] = nullptr; END }
