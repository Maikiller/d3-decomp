typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
#include <string.h>
typedef struct { const char *id; const void *data; } D;
void *sub_140d72770(D *descs, const char *id) {
    void *result = 0;
    D *desc = descs;
    if (desc && id) {
        for (; desc->id != 0; desc++) {
            if (strcmp(desc->id, id) == 0) { result = (void*)desc->data; break; }
        }
    }
    return result;
}
