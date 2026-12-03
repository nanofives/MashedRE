// TOOLCHAIN rw9044
// FLAGS: /O2 /Ob1 /G5
/* RACE-TICK-SRC-53DBA0-430250 (run 62, 2026-12-03): 75.6% -> 84.0% rw9044 (regs 84.9, ops 92.9, 219/225 ins). Not 100%.
   Lever: nested allocation ifs (`if (param) { verts; if (verts) { sorted; if (sorted) { tris; if (!tris) { free;
   return result; } ... free; return result; } } free(param); } return 0;`). This gives the original's exit topology:
   verts/sorted failures share the free block 0x0053de31 that falls into the bare `return 0` tail 0x0053de3a (also the
   param-NULL target), and the tris failure keeps its own inline `free; return result` (0x0053dc49). Semantics unchanged:
   result is 0 on every early exit. Residual: the original has two zero registers at entry (esi for the hints, compares
   and the +0x30/+0x10 stores, ebx for result = 0 at 0x0053dbb6 and `mov eax, ebx` at 0x0053de3c), ours one (ebx); after
   the FUN_0053d5a0 call the original zeroes esi (0x0053dd03) and compares tree / map / numTris / root->type against it. */
/* RACE-LOAD-WALLS-RW-3 (run 58, 2026-12-01): 74.2% -> 75.6% rw9044. Not 100%, not admitted. Three edits, each semantics-
   preserving: (1) the original stores the root index through `lea ecx, [esp+0x10]` (0x0053dd55), the same frame slot
   that holds result (stored at 0x0053dbb6, returned at 0x0053dc45 and 0x0053de1f), so stack[0].dst points at result's
   storage (result is overwritten afterwards on every path: 0x0053dd16, 0x0053dd4c, 0x0053de0c); (2) one early `return result` per failed allocation
   (the original has four exit tails: FUN_0053e790 calls at 0x0053dc40, 0x0053de1a and 0x0053de32, and the bare tail at
   0x0053de3a), 73.3 alone, 74.7 with (1);
   (3) map copied to a local before the FUN_0053e7f0 call (the original loads it into ebp at 0x0053dce2, before the call at 0x0053dcea): 75.1.
   match_permute.py (2924 compiles, seed 584) moved `result = 0;` below the first RwMalloc: 75.6. equiv.py (1ed7ceb1a):
   NOT-PROVEN branch-condition at orig 0x0053dd23. Residual: result returned from ebx on the two early paths
   (`mov eax, ebx` at 0x0053de3c; c2 here propagates the constant), the jmp into the loop body (0x0053dd67 -> 0x0053dd6d). */
/* RACE-LOAD-WALLS-RW-2 (run 58, 2026-12-01): rewritten from the raw g2s body as typed C, 66.2% -> 74.2% (rw9044 and ddk
   both 74.2, regs 76.9%, 206/225 ins). Not 100%, not promoted. Types: the 0x3c-byte build-param record of 0x0053dea0
   (verts +4, tris +8, triangle base +0xc, depth +0x10, bbox +0x14 (FUN_004c1800 / FUN_004c1840), numTris +0x2c, firstTri
   +0x30, sorted +0x38); output node 16 bytes as two 8-byte halves {type, leaf count, index, split value}, left half
   type | 1 at +0 (0x0053dd80), right half type at +8 (0x0053dd78); traversal stack of 33 {dst, node} pairs at frame
   +0x20 (0x0053dd61). Moved it: numNodes = FUN_0053e7f0(root) - 1 as its own statement (the original calls
   0x0053e7f0 before any FUN_0053d5a0 argument, 0x0053dcef); firstTri (+0x30) zeroed, not numSorted; a separate
   dummy u16 for the root's index store (the original's [esp+0x10] slot, shared with the result after the loop).
   Residual: the original keeps two zero registers (ebx = result 0, esi = constant 0 after 0x0053dd03) where c2
   here uses one; the tris-alloc failure path keeps its own epilogue (0x0053dc49) where ours merges it; map lives in
   ebp loaded before the 0x0053e7f0 call (0x0053dcdc), ours in esi after it; loop entry rotation (jmp 0x0053dd6d).
   Tried without gain: early returns per allocation (60.9), explicit result = 0 on tree == NULL (70.7), while / for
   loop forms, nodeIndex as u16 (shl 4 + and) against int with a byte-offset induction, int dummy (73.3), map copy /
   ternary / noMap flag, two match_permute.py runs (2902 and 2058 compiles, best 72.4 / 74.2). equiv.py (tool commit
   1ed7ceb1a): NOT-PROVEN branch-condition at 0x0053dd23 (map reloaded after the call in ours). */
// h3: 66.2% regs 76.0% (raw converter form with cxx fixes: code typedef arity and pointer prototypes, DDK score unchanged).
/* MATCH-RWL03 0x0053dba0: raw g2s.py output (re/tools/match/g2s.py on decomp_pc.py --port --callees), body
   unchanged; globals moved to MGLOBAL. Score: see verify/matchrwl03_20261108/results.tsv. */
/* ---- MATCH-S11 preamble (same text in every re/match/s11 source; not part of any function body) ----
   C under the DDK (match.py), C++ under VS2022 when the port includes this file (MATCH_PORT). */
#ifndef MATCH_PREAMBLE
#define MATCH_PREAMBLE
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned __int64 undefined8;
typedef unsigned int uint; typedef unsigned short ushort; typedef unsigned char uchar; typedef unsigned char byte;
typedef unsigned long ulong; typedef __int64 longlong; typedef unsigned __int64 ulonglong; typedef signed char sbyte;
typedef unsigned short word; typedef unsigned int dword; typedef long double float10;
#ifndef __cplusplus
typedef unsigned char bool;
#endif
#ifdef __cplusplus
/* port: a global is a reference to its original address (the exe maps the original data range) */
#define MGLOBAL(T, n, a) static T &n = *(T *)(a)
#define MGLOBALA(T, n, N, a) static T (&n)[N] = *(T (*)[N])(a)
#else
#define MGLOBAL(T, n, a) extern T n
#define MGLOBALA(T, n, N, a) extern T n[N]
#endif
#endif
/* ---- end preamble ---- */
MGLOBAL(int, DAT_007d3ff8, 0x007d3ff8);
typedef void *(*MallocFn)(unsigned int, unsigned int);
#define RwMalloc(s,h) ((*(MallocFn *)(DAT_007d3ff8 + 0x108))((s),(h)))
typedef struct { float x, y, z; } V3;
typedef struct { V3 sup; V3 inf; } BBox;
typedef struct { V3 *pos; unsigned int flags; float key; } CVert;
typedef struct { unsigned short *idx; int unk; } CTri;
typedef struct { unsigned int numVerts; CVert *verts; CTri *tris; unsigned short *triBase; unsigned int depth; BBox bbox;
                 unsigned int numTris; unsigned int firstTri; unsigned int numSorted; CVert **sorted; } BuildParam;
typedef struct Node Node;
struct Node { int type; Node *left; Node *right; float leftValue; float rightValue; };
typedef struct { unsigned char type; unsigned char leafPolygons; unsigned short index; float value; } Branch;
typedef struct { Branch left; Branch right; } OutNode;
typedef struct { char pad[0x20]; OutNode *nodes; unsigned short *map; } CollTree;
typedef struct { unsigned short *dst; Node *node; } StackEntry;
void FUN_004c1800(BBox *bb, V3 *v);
void FUN_004c1840(BBox *bb, V3 *v);
CollTree *FUN_0053d5a0(unsigned short numTris, unsigned short numNodes, BBox *bb, unsigned int noMap);
void FUN_0053de50(Node *p0);
Node *FUN_0053dea0(BuildParam *p0);
void FUN_0053e790(BuildParam *p0);
int FUN_0053e7f0(Node *p0);
// MATCH: 0x0053dba0 FUN_0053dba0
CollTree *FUN_0053dba0(int numVerts, V3 *verts, int numTris, unsigned short *tris, unsigned short *map)
{
  CollTree *result;
  BuildParam *param;
  Node *root;
  CollTree *tree;
  int i;
  int top;
  int nodeIndex;
  OutNode *out;
  Node *node;
  Node *child;
  int numNodes;
  unsigned short *m;
  StackEntry stack[33];

  result = 0;
  param = (BuildParam *)RwMalloc(sizeof(BuildParam), 0);
  if (param) {
    param->verts = (CVert *)RwMalloc(numVerts * sizeof(CVert), 0);
    if (param->verts) {
      param->sorted = (CVert **)RwMalloc(numVerts * sizeof(CVert *), 0);
      if (param->sorted) {
        param->tris = (CTri *)RwMalloc(numTris * sizeof(CTri), 0);
        if (!param->tris) {
          FUN_0053e790(param);
          return result;
        }
        param->firstTri = 0;
        param->depth = 0;
        param->numTris = numTris;
        param->numVerts = numVerts;
        param->triBase = tris;
        FUN_004c1800(&param->bbox, verts);
        for (i = 0; i < numVerts; i++) {
          FUN_004c1840(&param->bbox, &verts[i]);
          param->verts[i].pos = &verts[i];
        }
        for (i = 0; i < numTris; i++) {
          param->tris[i].idx = &tris[i * 4];
        }
        root = FUN_0053dea0(param);
        if (root) {
          m = map;
        numNodes = FUN_0053e7f0(root) - 1;
          tree = FUN_0053d5a0((unsigned short)param->numTris, (unsigned short)numNodes, &param->bbox, m == 0);
          if (tree) {
            unsigned int j;
            if (!m) {
              m = tree->map;
            }
            for (j = 0; j < param->numTris; j++) {
              m[j] = (unsigned short)(((int)param->tris[j].idx - (int)param->triBase) >> 3);
            }
            if (root->type >= 0) {
              top = 0;
              stack[0].dst = (unsigned short *)&result;
              nodeIndex = 0;
              stack[0].node = root;
              do {
                out = &tree->nodes[nodeIndex];
                node = stack[top].node;
                *stack[top].dst = (unsigned short)nodeIndex;
                out->right.type = (unsigned char)node->type;
                out->left.type = (unsigned char)(node->type | 1);
                out->left.value = node->leftValue;
                out->right.value = node->rightValue;
                child = node->right;
                if (child->type < 0) {
                  out->right.leafPolygons = *(unsigned char *)&((unsigned short *)child)[2];
                  out->right.index = ((unsigned short *)child)[3];
                } else {
                  out->right.leafPolygons = 0xff;
                  stack[top].node = node->right;
                  stack[top].dst = &out->right.index;
                  top++;
                }
                child = node->left;
                if (child->type < 0) {
                  out->left.leafPolygons = *(unsigned char *)&((unsigned short *)child)[2];
                  out->left.index = ((unsigned short *)child)[3];
                } else {
                  out->left.leafPolygons = 0xff;
                  stack[top].node = node->left;
                  stack[top].dst = &out->left.index;
                  top++;
                }
                nodeIndex++;
                top--;
              } while (top >= 0);
            }
          }
          result = tree;
          FUN_0053de50(root);
        }
        FUN_0053e790(param);
        return result;
      }
    }
    FUN_0053e790(param);
  }
  return 0;
}
