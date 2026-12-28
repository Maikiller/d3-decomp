typedef unsigned long long u64;
typedef long long i64;
typedef unsigned int u32;
typedef unsigned char u8;
#include <string.h>
extern "C" void sub_140c14620(void*);
extern "C" void sub_140c14410(void* a, void* b) {
  if (b) {
    sub_140c14620(b);
    (*(void (**)(void*, void*))(*(char**)a + 0x38))(a, b);
  }
}
