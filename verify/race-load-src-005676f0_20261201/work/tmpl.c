typedef struct Desc76f0 { int data; int zero; int n; } Desc76f0;                 /* 12-byte descriptor */
typedef struct Set2_76f0 { Desc76f0 d[9]; } Set2_76f0;                             /* param_2, 0x00..0x6b */
typedef struct Set3_76f0 { int m; int pad4; int pad8; int mn; Desc76f0 d[23]; } Set3_76f0; /* param_3, 0x00..0x123 */
typedef struct Arena76f0 { int f0; int f4; int cur; } Arena76f0;                   /* cursor at +8 */

#define ALIGN16_76F0(x) (((x) + 0xf) & ~0xf)
@CARVE@

// MATCH: 0x005676f0 FUN_005676f0
void FUN_005676f0(Arena76f0 *arena, Set2_76f0 *s2, Set3_76f0 *s3, int *base, int n5, int n6, int n7, int n8)
{
  int third = n5 / 3;
  int sz5x4 = ALIGN16_76F0(n5 * 4);
  int sz5x64 = ALIGN16_76F0(n5 * 64);
  int szq = ALIGN16_76F0((n5 / 4) * 16);
  int sz3 = ALIGN16_76F0(third * 4);
  int sz6x48 = ALIGN16_76F0(n6 * 48);
  int sz6x32 = ALIGN16_76F0(n6 * 32);
  int sz7x4 = ALIGN16_76F0(n7 * 4);
  int sz7x8 = ALIGN16_76F0(n7 * 8);
  int sz7x64 = ALIGN16_76F0(n7 * 64);
  int sz8x4 = ALIGN16_76F0(n8 * 4);
  int total, off;

  total = @TOTAL@;

  arena->cur = ALIGN16_76F0(arena->cur);
  *base = arena->cur;
  arena->cur = ALIGN16_76F0(arena->cur + total);

  off = 0;
  CARVE_76F0(s2->d[2].data, sz5x4);
  CARVE_76F0(s2->d[3].data, sz5x4);
  CARVE_76F0(s2->d[4].data, sz6x32);
  CARVE_76F0(s2->d[6].data, sz7x64);
  CARVE_76F0(s2->d[5].data, sz7x4);
  CARVE_76F0(s2->d[1].data, szq);
  CARVE_76F0(s2->d[0].data, szq);
  CARVE_76F0(s2->d[7].data, sz8x4);
  CARVE_76F0(s2->d[8].data, sz8x4);
  s2->d[4].n = n6;
  s2->d[6].n = n7;
  s2->d[3].n = ALIGN16_76F0(n5);
  s2->d[2].n = ALIGN16_76F0(n5);
  s2->d[1].n = ALIGN16_76F0(n5);
  s2->d[0].n = ALIGN16_76F0(n5);
  s2->d[5].n = n7;
  s2->d[7].n = n8;
  s2->d[8].n = n8;
  s2->d[3].zero = 0;
  s2->d[2].zero = 0;
  s2->d[4].zero = 0;
  s2->d[6].zero = 0;
  s2->d[5].zero = 0;
  s2->d[1].zero = 0;
  s2->d[0].zero = 0;
  s2->d[7].zero = 0;
  s2->d[8].zero = 0;

  CARVE_76F0(s3->d[22].data, sz6x48);
  CARVE_76F0(s3->d[21].data, sz6x32);
  CARVE_76F0(s3->m, sz5x64);
  CARVE_76F0(s3->d[0].data, sz5x4);
  CARVE_76F0(s3->d[1].data, sz5x4);
  CARVE_76F0(s3->d[2].data, sz5x4);
  CARVE_76F0(s3->d[3].data, sz5x4);
  CARVE_76F0(s3->d[4].data, sz5x4);
  CARVE_76F0(s3->d[5].data, sz5x4);
  CARVE_76F0(s3->d[6].data, sz5x4);
  CARVE_76F0(s3->d[10].data, sz5x4);
  CARVE_76F0(s3->d[7].data, sz5x4);
  CARVE_76F0(s3->d[8].data, sz5x4);
  CARVE_76F0(s3->d[9].data, sz5x4);
  CARVE_76F0(s3->d[11].data, sz5x4);
  CARVE_76F0(s3->d[12].data, sz3);
  CARVE_76F0(s3->d[13].data, sz7x8);
  CARVE_76F0(s3->d[14].data, sz7x4);
  CARVE_76F0(s3->d[15].data, sz8x4);
  CARVE_76F0(s3->d[16].data, sz8x4);
  CARVE_76F0(s3->d[17].data, sz8x4);
  CARVE_76F0(s3->d[18].data, sz8x4);
  s3->d[22].n = n6;
  s3->d[21].n = n6;
  s3->mn = n5;
  s3->d[0].n = n5;
  s3->d[1].n = n5;
  s3->d[2].n = n5;
  s3->d[3].n = n5;
  s3->d[4].n = n5;
  s3->d[5].n = n5;
  s3->d[6].n = n5;
  s3->d[10].n = n5;
  s3->d[7].n = n5;
  s3->d[8].n = n5;
  s3->d[9].n = n5;
  s3->d[11].n = n5;
  s3->d[12].n = third;
  s3->d[13].n = n7;
  s3->d[14].n = n7;
  s3->d[15].n = n8;
  s3->d[16].n = n8;
  s3->d[17].n = n8;
  s3->d[18].n = n8;
}
