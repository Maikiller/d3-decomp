typedef unsigned long long u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { char *next_in; u32 avail_in, ti_lo, ti_hi; char *next_out; u32 avail_out, to_lo, to_hi; } strm_t;
typedef struct { strm_t *strm; u8 pad[0x48]; u8 *zbits; u8 pad2[0x1c]; int numZ; int pos; } E;
u8 sub_1409e8660(E *s) {
  u8 progress = 0;
  while (1) {
    if (s->strm->avail_out == 0) break;
    if (s->pos >= s->numZ) break;
    progress = 1;
    *(s->strm->next_out) = s->zbits[s->pos];
    s->pos++;
    s->strm->avail_out--;
    s->strm->next_out++;
    s->strm->to_lo++;
    if (s->strm->to_lo == 0) s->strm->to_hi++;
  }
  return progress;
}
