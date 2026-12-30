// SPDX-License-Identifier: GPL-3.0-or-later
// Written by ~/tools/jd990_re/scripts/translate.py: not to be changed by hand.
// The programs that the JD-990's system writes into its two effects chips, part by part, word by word as the chip runs them, the delays of their
// accumulators resolved. Csp::interpret gives the same samples, and runs whatever is not here. A part is known by its words and their fixed coefficients.
#include "vault_jd990_core.hpp"
#include <algorithm>
namespace amalthea::jd990 {
namespace {
inline i32 nar(i32 v) { return i32(u32(v) << 8) >> 8; }
inline i32 sat(i32 v) { return std::clamp(v, -0x800000, 0x7fffff); }
inline i32 wr(i64 v) { return i32(u32(v) << 2) >> 2; }
inline i64 mul(i32 a, i32 b) { return i64(a) * b; }
inline i64 absolute(i32 a, i32 b) { const i64 p = i64(a) * b; return (a ^ b) < 0 ? ~p : p; }
inline i64 negative(i32 a, i32 b) { const i64 p = i64(a) * b; return p ? (p < 0 ? p : ~p) & 0x3fffffffff : i64((a ^ b) >> 31) ^ 0x3fffffffff; }
inline i32 between(i32 m) { const i32 f = 0x8000 + (~(m < 0 ? ~m : m) >> 8) + (m < 0); return m < 0 ? -f : f; }

// chip 1, words 0 to 83
void c1p0k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[234], c.coefficient[0]) >> 15);
  const i32 v2 = wr(mul(m[234], c.coefficient[2]) >> 15);
  const i32 s4 = m[3] = sat(v0);
  const i32 v5 = 0;
  const i32 s7 = m[4] = sat(v2);
  const i32 v8 = wr(mul(m[235], c.coefficient[8]) >> 15);
  const i32 v9 = wr(v8 + (mul(m[3], 16384) >> 14));
  const i32 s10 = m[5] = sat(v5);
  const i32 v11 = wr(mul(m[235], c.coefficient[11]) >> 15);
  const i32 v12 = wr(v11 + (mul(m[4], 16384) >> 14));
  const i32 s13 = m[3] = sat(v9);
  const i32 v14 = 0;
  const i32 v15 = wr(v14 + (mul(m[5], 16384) >> 14));
  const i32 s16 = m[4] = sat(v12);
  const i32 v17 = wr(mul(m[236], c.coefficient[17]) >> 15);
  const i32 v18 = wr(v17 + (mul(m[3], 16384) >> 14));
  const i32 s19 = m[5] = sat(v15);
  const i32 v20 = wr(mul(m[236], c.coefficient[20]) >> 15);
  const i32 v21 = wr(v20 + (mul(m[4], 16384) >> 14));
  const i32 s22 = m[3] = sat(v18);
  const i32 s23 = m[254] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s24 = m[4] = sat(v21);
  const i32 v25 = 0;
  const i32 v26 = wr(v25 + (mul(m[5], 16384) >> 14));
  const i32 v27 = wr(mul(m[237], c.coefficient[27]) >> 15);
  const i32 v28 = wr(v27 + (mul(m[3], 16384) >> 14));
  const i32 s29 = m[5] = sat(v26);
  const i32 v30 = wr(mul(m[237], c.coefficient[30]) >> 15);
  const i32 v31 = wr(v30 + (mul(m[4], 16384) >> 14));
  const i32 s32 = m[3] = sat(v28);
  const i32 v33 = 0;
  const i32 v34 = wr(v33 + (mul(m[5], 16384) >> 14));
  const i32 s35 = m[4] = sat(v31);
  const i32 v36 = wr(mul(m[238], c.coefficient[36]) >> 15);
  const i32 v37 = wr(v36 + (mul(m[3], 16384) >> 14));
  const i32 s38 = m[5] = sat(v34);
  const i32 v39 = wr(mul(m[238], c.coefficient[39]) >> 15);
  const i32 v40 = wr(v39 + (mul(m[4], 16384) >> 14));
  const i32 s41 = m[3] = sat(v37);
  const i32 v42 = 0;
  const i32 v43 = wr(v42 + (mul(m[5], 16384) >> 14));
  const i32 s44 = m[4] = sat(v40);
  const i32 v45 = wr(mul(m[239], c.coefficient[45]) >> 15);
  const i32 v46 = wr(v45 + (mul(m[3], 16384) >> 14));
  const i32 s47 = m[5] = sat(v43);
  const i32 v48 = wr(mul(m[239], c.coefficient[48]) >> 15);
  const i32 v49 = wr(v48 + (mul(m[4], 16384) >> 14));
  const i32 s50 = m[3] = sat(v46);
  const i32 v51 = 0;
  const i32 v52 = wr(v51 + (mul(m[5], 16384) >> 14));
  const i32 s53 = m[4] = sat(v49);
  const i32 s54 = m[255] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s55 = m[5] = sat(v52);
  const i32 v56 = wr(mul(m[240], c.coefficient[56]) >> 15);
  const i32 v57 = wr(v56 + (mul(m[3], 16384) >> 14));
  const i32 v58 = wr(mul(m[240], c.coefficient[58]) >> 15);
  const i32 v59 = wr(v58 + (mul(m[4], 16384) >> 14));
  const i32 s60 = m[3] = sat(v57);
  const i32 v61 = 0;
  const i32 v62 = wr(v61 + (mul(m[5], 16384) >> 14));
  const i32 s63 = m[4] = sat(v59);
  const i32 v64 = wr(mul(m[241], c.coefficient[64]) >> 15);
  const i32 v65 = wr(v64 + (mul(m[3], 16384) >> 14));
  const i32 s66 = m[5] = sat(v62);
  const i32 v67 = wr(mul(m[241], c.coefficient[67]) >> 15);
  const i32 v68 = wr(v67 + (mul(m[4], 16384) >> 14));
  const i32 s69 = m[3] = sat(v65);
  const i32 v70 = 0;
  const i32 v71 = wr(v70 + (mul(m[5], 16384) >> 14));
  const i32 s72 = m[4] = sat(v68);
  const i32 v73 = wr(mul(m[242], c.coefficient[73]) >> 15);
  const i32 v74 = wr(v73 + (mul(m[3], 16384) >> 14));
  const i32 s75 = m[5] = sat(v71);
  const i32 v76 = wr(mul(m[242], c.coefficient[76]) >> 15);
  const i32 v77 = wr(v76 + (mul(m[4], 16384) >> 14));
  const i32 s78 = m[3] = sat(v74);
  const i32 v79 = 0;
  const i32 v80 = wr(v79 + (mul(m[5], 16384) >> 14));
  const i32 s81 = m[4] = sat(v77);
  const i32 v82 = wr(mul(m[243], c.coefficient[82]) >> 15);
  const i32 v83 = wr(v82 + (mul(m[3], 16384) >> 14));
  c.hist[0][0] = v80; c.hist[0][1] = v80; c.hist[0][2] = v80; c.hist[1][0] = v83; c.hist[1][1] = v82; c.hist[1][2] = v71;
}
const u32 c1p0k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x20ea, 0x40000, 0x20ea, 0, 0x40c03, 0x20ea, 0, 0xc04, 0x30eb, 0x11003, 0xc05, 0x30eb, 0x11004, 0xe03, 0x30eb, 0x11005, 0xe04, 0x20ec, 0x10003, 0xe05, 0x20ec, 0x10004, 0xc03, 0x2fe, 0xc04, 0x20ec, 0x10005, 0x30ed, 0x11003, 0xc05, 0x30ed, 0x11004, 0xe03, 0x30ed, 0x11005, 0xe04, 0x20ee, 0x10003, 0xe05, 0x20ee, 0x10004, 0xc03, 0x20ee, 0x10005, 0xc04, 0x30ef, 0x11003, 0xc05, 0x30ef, 0x11004, 0xe03, 0x30ef, 0x11005, 0xe04, 0x2ff, 0xe05, 0x20f0, 0x10003, 0x20f0, 0x10004, 0xc03, 0x20f0, 0x10005, 0xc04, 0x30f1, 0x11003, 0xc05, 0x30f1, 0x11004, 0xe03, 0x30f1, 0x11005, 0xe04, 0x20f2, 0x10003, 0xe05, 0x20f2, 0x10004, 0xc03, 0x20f2, 0x10005, 0xc04, 0x30f3, 0x11003};
const i16 c1p0c[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 0, 0, 16384, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 0, 0, 16384, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384};
const u32 c1p0f[] = {0x48120905, 0x5012090, 0x41209};
const CspKind c1p0[] = {{c1p0k0w, c1p0c, c1p0k0}};
// chip 1, words 84 to 142
void c1p1k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[5] = sat(a2);
  const i32 s1 = m[256] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s2 = m[3] = sat(b0);
  const i32 v3 = wr(mul(m[243], c.coefficient[87]) >> 15);
  const i32 v4 = wr(v3 + (mul(m[4], 16384) >> 14));
  const i32 v5 = 0;
  const i32 v6 = wr(v5 + (mul(m[5], 16384) >> 14));
  const i32 s7 = m[4] = sat(v4);
  const i32 v8 = wr(mul(m[244], c.coefficient[92]) >> 15);
  const i32 v9 = wr(v8 + (mul(m[3], 16384) >> 14));
  const i32 s10 = m[5] = sat(v6);
  const i32 v11 = wr(mul(m[244], c.coefficient[95]) >> 15);
  const i32 v12 = wr(v11 + (mul(m[4], 16384) >> 14));
  const i32 s13 = m[3] = sat(v9);
  const i32 v14 = 0;
  const i32 v15 = wr(v14 + (mul(m[5], 16384) >> 14));
  const i32 s16 = m[4] = sat(v12);
  const i32 v17 = wr(mul(m[245], c.coefficient[101]) >> 15);
  const i32 v18 = wr(v17 + (mul(m[3], 16384) >> 14));
  const i32 s19 = m[5] = sat(v15);
  const i32 v20 = wr(mul(m[245], c.coefficient[104]) >> 15);
  const i32 v21 = wr(v20 + (mul(m[4], 16384) >> 14));
  const i32 s22 = m[3] = sat(v18);
  const i32 v23 = 0;
  const i32 v24 = wr(v23 + (mul(m[5], 16384) >> 14));
  const i32 s25 = m[4] = sat(v21);
  const i32 v26 = wr(mul(m[246], c.coefficient[110]) >> 15);
  const i32 v27 = wr(v26 + (mul(m[3], 16384) >> 14));
  const i32 s28 = m[5] = sat(v24);
  const i32 v29 = wr(mul(m[246], c.coefficient[113]) >> 15);
  const i32 v30 = wr(v29 + (mul(m[4], 16384) >> 14));
  const i32 s31 = m[3] = sat(v27);
  const i32 s32 = m[257] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s33 = m[4] = sat(v30);
  const i32 v34 = 0;
  const i32 v35 = wr(v34 + (mul(m[5], 16384) >> 14));
  const i32 v36 = wr(mul(m[247], c.coefficient[120]) >> 15);
  const i32 v37 = wr(v36 + (mul(m[3], 16384) >> 14));
  const i32 s38 = m[5] = sat(v35);
  const i32 v39 = wr(mul(m[247], c.coefficient[123]) >> 15);
  const i32 v40 = wr(v39 + (mul(m[4], 16384) >> 14));
  const i32 s41 = m[3] = sat(v37);
  const i32 v42 = 0;
  const i32 v43 = wr(v42 + (mul(m[5], 16384) >> 14));
  const i32 s44 = m[4] = sat(v40);
  const i32 v45 = wr(mul(m[248], c.coefficient[129]) >> 15);
  const i32 v46 = wr(v45 + (mul(m[3], 16384) >> 14));
  const i32 s47 = m[5] = sat(v43);
  const i32 v48 = wr(mul(m[248], c.coefficient[132]) >> 15);
  const i32 v49 = wr(v48 + (mul(m[4], 16384) >> 14));
  const i32 s50 = m[3] = sat(v46);
  const i32 v51 = 0;
  const i32 v52 = wr(v51 + (mul(m[5], 16384) >> 14));
  const i32 s53 = m[4] = sat(v49);
  const i32 v54 = wr(mul(m[249], c.coefficient[138]) >> 15);
  const i32 v55 = wr(v54 + (mul(m[3], 16384) >> 14));
  const i32 s56 = m[5] = sat(v52);
  const i32 v57 = wr(mul(m[249], c.coefficient[141]) >> 15);
  const i32 v58 = wr(v57 + (mul(m[4], 16384) >> 14));
  c.hist[0][0] = v52; c.hist[0][1] = v52; c.hist[0][2] = v52; c.hist[1][0] = v58; c.hist[1][1] = v57; c.hist[1][2] = v55;
}
const u32 c1p1k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc05, 0x300, 0xe03, 0x30f3, 0x11004, 0x30f3, 0x11005, 0xe04, 0x20f4, 0x10003, 0xe05, 0x20f4, 0x10004, 0xc03, 0x20f4, 0x10005, 0xc04, 0x30f5, 0x11003, 0xc05, 0x30f5, 0x11004, 0xe03, 0x30f5, 0x11005, 0xe04, 0x20f6, 0x10003, 0xe05, 0x20f6, 0x10004, 0xc03, 0x301, 0xc04, 0x20f6, 0x10005, 0x30f7, 0x11003, 0xc05, 0x30f7, 0x11004, 0xe03, 0x30f7, 0x11005, 0xe04, 0x20f8, 0x10003, 0xe05, 0x20f8, 0x10004, 0xc03, 0x20f8, 0x10005, 0xc04, 0x30f9, 0x11003, 0xc05, 0x30f9, 0x11004};
const i16 c1p1c[] = {0, 0, 0, 0, 16384, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 0, 0, 16384, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384};
const u32 c1p1f[] = {0x24120908, 0x2412090};
const CspKind c1p1[] = {{c1p1k0w, c1p1c, c1p1k0}};
// chip 1, words 143 to 238
void c1p2k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[3] = sat(b2);
  const i32 v1 = 0;
  const i32 v2 = wr(v1 + (mul(m[5], 16384) >> 14));
  const i32 s3 = m[4] = sat(b0);
  const i32 v4 = wr(mul(m[250], c.coefficient[147]) >> 15);
  const i32 v5 = wr(v4 + (mul(m[3], 16384) >> 14));
  const i32 s6 = m[5] = sat(v2);
  const i32 v7 = wr(mul(m[250], c.coefficient[150]) >> 15);
  const i32 v8 = wr(v7 + (mul(m[4], 16384) >> 14));
  const i32 s9 = m[3] = sat(v5);
  const i32 s10 = m[233] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s11 = m[4] = sat(v8);
  const i32 v12 = 0;
  const i32 v13 = wr(v12 + (mul(m[5], 16384) >> 14));
  const i32 v14 = wr(mul(m[251], c.coefficient[157]) >> 15);
  const i32 v15 = wr(v14 + (mul(m[3], 16384) >> 14));
  const i32 s16 = m[5] = sat(v13);
  const i32 v17 = wr(mul(m[251], c.coefficient[160]) >> 15);
  const i32 v18 = wr(v17 + (mul(m[4], 16384) >> 14));
  const i32 s19 = m[3] = sat(v15);
  const i32 v20 = 0;
  const i32 v21 = wr(mul(m[5], 16384) >> 14);
  const i32 s22 = m[4] = sat(v18);
  const i32 v23 = wr(mul(m[252], c.coefficient[166]) >> 15);
  const i32 v24 = wr(v23 + (mul(m[3], 16384) >> 14));
  const i32 s25 = m[5] = sat(v21);
  const i32 v26 = wr(mul(m[252], c.coefficient[169]) >> 15);
  const i32 v27 = wr(v26 + (mul(m[4], 16384) >> 14));
  const i32 s28 = m[3] = sat(v24);
  const i32 v29 = 0;
  const i32 v30 = wr(v29 + (mul(m[5], 16384) >> 14));
  const i32 s31 = m[4] = sat(v27);
  const i32 v32 = wr(mul(m[253], c.coefficient[175]) >> 15);
  const i32 v33 = wr(v32 + (mul(m[3], 16384) >> 14));
  const i32 s34 = m[5] = sat(v30);
  const i32 v35 = wr(mul(m[253], c.coefficient[178]) >> 15);
  const i32 v36 = wr(v35 + (mul(m[4], 16384) >> 14));
  const i32 s37 = m[3] = sat(v33);
  const i32 v38 = 0;
  const i32 v39 = wr(v38 + (mul(m[5], 16384) >> 14));
  const i32 s40 = m[4] = sat(v36);
  const i32 v41 = wr(mul(m[254], c.coefficient[184]) >> 15);
  const i32 v42 = wr(v41 + (mul(m[3], 16384) >> 14));
  const i32 s43 = m[5] = sat(v39);
  const i32 s44 = m[234] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s45 = m[3] = sat(v42);
  const i32 v46 = wr(mul(m[254], c.coefficient[189]) >> 15);
  const i32 v47 = wr(v46 + (mul(m[4], 16384) >> 14));
  const i32 v48 = 0;
  const i32 v49 = wr(v48 + (mul(m[5], 16384) >> 14));
  const i32 s50 = m[4] = sat(v47);
  const i32 v51 = wr(mul(m[255], c.coefficient[194]) >> 15);
  const i32 v52 = wr(v51 + (mul(m[3], 16384) >> 14));
  const i32 s53 = m[5] = sat(v49);
  const i32 v54 = wr(mul(m[255], c.coefficient[197]) >> 15);
  const i32 v55 = wr(v54 + (mul(m[4], 16384) >> 14));
  const i32 s56 = m[3] = sat(v52);
  const i32 v57 = 0;
  const i32 v58 = wr(v57 + (mul(m[5], 16384) >> 14));
  const i32 s59 = m[4] = sat(v55);
  const i32 v60 = wr(mul(m[256], c.coefficient[203]) >> 15);
  const i32 v61 = wr(v60 + (mul(m[3], 16384) >> 14));
  const i32 s62 = m[5] = sat(v58);
  const i32 v63 = wr(mul(m[256], c.coefficient[206]) >> 15);
  const i32 v64 = wr(v63 + (mul(m[4], 16384) >> 14));
  const i32 s65 = m[3] = sat(v61);
  const i32 v66 = 0;
  const i32 v67 = wr(v66 + (mul(m[5], 16384) >> 14));
  const i32 s68 = m[4] = sat(v64);
  const i32 v69 = wr(mul(m[257], c.coefficient[212]) >> 15);
  const i32 v70 = wr(v69 + (mul(m[3], 16384) >> 14));
  const i32 s71 = m[5] = sat(v67);
  const i32 v72 = wr(mul(m[257], c.coefficient[215]) >> 15);
  const i32 v73 = wr(v72 + (mul(m[4], 16384) >> 14));
  const i32 s74 = m[3] = sat(v70);
  const i32 s75 = m[235] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s76 = m[4] = sat(v73);
  const i32 v77 = 0;
  const i32 v78 = wr(v77 + (mul(m[5], 16384) >> 14));
  const i32 s81 = m[5] = sat(v78);
  const i32 v87 = wr(mul(m[3], 22131) >> 14);
  const i32 v88 = wr(mul(m[4], 22131) >> 14);
  const i32 s90 = m[258] = sat(v87); const i32 v90 = wr(mul(s90, c.coefficient[233]) >> 14);
  const i32 v91 = wr(v90 + (mul(m[259], c.coefficient[234]) >> 15));
  const i32 v92 = wr(v91 + (mul(m[261], c.coefficient[235]) >> 15));
  const i32 s93 = m[268] = sat(v88); const i32 v93 = wr(mul(s93, c.coefficient[236]) >> 14);
  const i32 v94 = wr(v93 + (mul(m[269], c.coefficient[237]) >> 15));
  const i32 v95 = wr(v94 + (mul(m[271], c.coefficient[238]) >> 15));
  c.hist[0][0] = v92; c.hist[0][1] = v92; c.hist[0][2] = v92; c.hist[1][0] = v95; c.hist[1][1] = v94; c.hist[1][2] = v93;
}
const u32 c1p2k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xe03, 0x30f9, 0x11005, 0xe04, 0x20fa, 0x10003, 0xe05, 0x20fa, 0x10004, 0xc03, 0x2e9, 0xc04, 0x20fa, 0x10005, 0x30fb, 0x11003, 0xc05, 0x30fb, 0x11004, 0xe03, 0x30fb, 0x13005, 0xe04, 0x20fc, 0x10003, 0xe05, 0x20fc, 0x10004, 0xc03, 0x20fc, 0x10005, 0xc04, 0x30fd, 0x11003, 0xc05, 0x30fd, 0x11004, 0xe03, 0x30fd, 0x11005, 0xe04, 0x20fe, 0x10003, 0xe05, 0x2ea, 0xc03, 0x20fe, 0x10004, 0x20fe, 0x10005, 0xc04, 0x30ff, 0x11003, 0xc05, 0x30ff, 0x11004, 0xe03, 0x30ff, 0x11005, 0xe04, 0x2100, 0x10003, 0xe05, 0x2100, 0x10004, 0xc03, 0x2100, 0x10005, 0xc04, 0x3101, 0x11003, 0xc05, 0x3101, 0x11004, 0xe03, 0x2eb, 0xe04, 0x43101, 0x51005, 0, 0x40000, 0x40e05, 0x40000, 0x40000, 0x40000, 0, 0, 0x52003, 0x13004, 0, 0x12d02, 0x103, 0x105, 0x13f0c, 0x110d, 0x110f};
const i16 c1p2c[] = {0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 0, 0, 16384, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 0, 0, 16384, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 16384, 0, 0, 0, 0, 16384, 0, 0, 0, 0, 0, 0, 0, 0, 22131, 22131, 0, 0, 0, 0, 0, 0, 0};
const u32 c1p2f[] = {0x4824090, 0x90484209, 0xfc000120};
const CspKind c1p2[] = {{c1p2k0w, c1p2c, c1p2k0}};
// chip 1, words 239 to 241
void c1p3k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[260] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[239]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[261], c.coefficient[240]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[263], c.coefficient[241]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p3k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2d04, 0x105, 0x107};
void c1p3k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[260] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[239]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[261], c.coefficient[240]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[263], c.coefficient[241]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p3k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2d04, 0x10105, 0x107};
void c1p3k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[260] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[239]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[261], c.coefficient[240]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[263], c.coefficient[241]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p3k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12d04, 0x105, 0x107};
void c1p3k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[260] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[239]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[261], c.coefficient[240]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[263], c.coefficient[241]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p3k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12d04, 0x10105, 0x107};
void c1p3k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[260] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[239]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[261], c.coefficient[240]) >> 13));
  const i32 v2 = wr(v1 + (mul(m[263], c.coefficient[241]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p3k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12d04, 0x20105, 0x107};
void c1p3k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[260] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[239]) >> 13);
  const i32 v1 = wr(v0 + (mul(m[261], c.coefficient[240]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[263], c.coefficient[241]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p3k5w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x22d04, 0x105, 0x107};
void c1p3k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[260] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[239]) >> 13);
  const i32 v1 = wr(v0 + (mul(m[261], c.coefficient[240]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[263], c.coefficient[241]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p3k6w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x22d04, 0x10105, 0x107};
void c1p3k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[260] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[239]) >> 13);
  const i32 v1 = wr(v0 + (mul(m[261], c.coefficient[240]) >> 13));
  const i32 v2 = wr(v1 + (mul(m[263], c.coefficient[241]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p3k7w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x22d04, 0x20105, 0x107};
const i16 c1p3c[] = {0, 0, 0};
const u32 c1p3f[] = {0x7};
const CspKind c1p3[] = {{c1p3k0w, c1p3c, c1p3k0}, {c1p3k1w, c1p3c, c1p3k1}, {c1p3k2w, c1p3c, c1p3k2}, {c1p3k3w, c1p3c, c1p3k3}, {c1p3k4w, c1p3c, c1p3k4}, {c1p3k5w, c1p3c, c1p3k5}, {c1p3k6w, c1p3c, c1p3k6}, {c1p3k7w, c1p3c, c1p3k7}};
// chip 1, words 242 to 243
void c1p4k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[270] = sat(b2); const i32 v0 = wr(mul(s0, c.coefficient[242]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[271], c.coefficient[243]) >> 15));
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v0; c.hist[1][2] = b0;
}
const u32 c1p4k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x3f0e, 0x110f};
void c1p4k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[270] = sat(b2); const i32 v0 = wr(mul(s0, c.coefficient[242]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[271], c.coefficient[243]) >> 14));
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v0; c.hist[1][2] = b0;
}
const u32 c1p4k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x3f0e, 0x1110f};
void c1p4k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[270] = sat(b2); const i32 v0 = wr(mul(s0, c.coefficient[242]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[271], c.coefficient[243]) >> 13));
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v0; c.hist[1][2] = b0;
}
const u32 c1p4k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x3f0e, 0x2110f};
void c1p4k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[270] = sat(b2); const i32 v0 = wr(mul(s0, c.coefficient[242]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[271], c.coefficient[243]) >> 15));
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v0; c.hist[1][2] = b0;
}
const u32 c1p4k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x13f0e, 0x110f};
void c1p4k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[270] = sat(b2); const i32 v0 = wr(mul(s0, c.coefficient[242]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[271], c.coefficient[243]) >> 14));
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v0; c.hist[1][2] = b0;
}
const u32 c1p4k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x13f0e, 0x1110f};
void c1p4k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[270] = sat(b2); const i32 v0 = wr(mul(s0, c.coefficient[242]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[271], c.coefficient[243]) >> 13));
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v0; c.hist[1][2] = b0;
}
const u32 c1p4k5w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x13f0e, 0x2110f};
void c1p4k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[270] = sat(b2); const i32 v0 = wr(mul(s0, c.coefficient[242]) >> 13);
  const i32 v1 = wr(v0 + (mul(m[271], c.coefficient[243]) >> 15));
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v0; c.hist[1][2] = b0;
}
const u32 c1p4k6w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x23f0e, 0x110f};
void c1p4k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[270] = sat(b2); const i32 v0 = wr(mul(s0, c.coefficient[242]) >> 13);
  const i32 v1 = wr(v0 + (mul(m[271], c.coefficient[243]) >> 14));
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v0; c.hist[1][2] = b0;
}
const u32 c1p4k7w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x23f0e, 0x1110f};
void c1p4k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[270] = sat(b2); const i32 v0 = wr(mul(s0, c.coefficient[242]) >> 13);
  const i32 v1 = wr(v0 + (mul(m[271], c.coefficient[243]) >> 13));
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v0; c.hist[1][2] = b0;
}
const u32 c1p4k8w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x23f0e, 0x2110f};
const i16 c1p4c[] = {0, 0};
const u32 c1p4f[] = {0x3};
const CspKind c1p4[] = {{c1p4k0w, c1p4c, c1p4k0}, {c1p4k1w, c1p4c, c1p4k1}, {c1p4k2w, c1p4c, c1p4k2}, {c1p4k3w, c1p4c, c1p4k3}, {c1p4k4w, c1p4c, c1p4k4}, {c1p4k5w, c1p4c, c1p4k5}, {c1p4k6w, c1p4c, c1p4k6}, {c1p4k7w, c1p4c, c1p4k7}, {c1p4k8w, c1p4c, c1p4k8}};
// chip 1, words 244 to 253
void c1p5k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(b0 + (mul(m[273], c.coefficient[244]) >> 15));
  const i32 s1 = m[262] = sat(a1);
  const i32 v2 = wr(mul(m[265], c.coefficient[246]) >> 15);
  const i32 v3 = wr(v2 + (mul(m[267], c.coefficient[247]) >> 14));
  const i32 s4 = m[272] = sat(v0);
  const i32 v5 = wr(mul(m[275], c.coefficient[249]) >> 15);
  const i32 v6 = wr(v5 + (mul(m[277], c.coefficient[250]) >> 14));
  const i32 s7 = m[236] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s8 = m[266] = sat(v3); const i32 v8 = wr(mul(s8, 16384) >> 14);
  const i32 v9 = wr(v8 + (mul(m[262], c.coefficient[253]) >> 15));
  c.hist[0][0] = v9; c.hist[0][1] = v8; c.hist[0][2] = v3; c.hist[1][0] = v6; c.hist[1][1] = v6; c.hist[1][2] = v6;
}
const u32 c1p5k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x1111, 0xd06, 0x2109, 0x1010b, 0xf10, 0x3113, 0x11115, 0x2ec, 0x12d0a, 0x106};
void c1p5k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(b0 + (mul(m[273], c.coefficient[244]) >> 15));
  const i32 s1 = m[262] = sat(a1);
  const i32 v2 = wr(mul(m[265], c.coefficient[246]) >> 15);
  const i32 v3 = wr(v2 + (mul(m[267], c.coefficient[247]) >> 14));
  const i32 s4 = m[272] = sat(v0);
  const i32 v5 = wr(mul(m[275], c.coefficient[249]) >> 15);
  const i32 v6 = wr(v5 + (mul(m[277], c.coefficient[250]) >> 14));
  const i32 s7 = m[236] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s8 = m[266] = sat(v3); const i32 v8 = wr(mul(s8, 16384) >> 14);
  const i32 v9 = wr(v8 + (mul(m[262], c.coefficient[253]) >> 14));
  c.hist[0][0] = v9; c.hist[0][1] = v8; c.hist[0][2] = v3; c.hist[1][0] = v6; c.hist[1][1] = v6; c.hist[1][2] = v6;
}
const u32 c1p5k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x1111, 0xd06, 0x2109, 0x1010b, 0xf10, 0x3113, 0x11115, 0x2ec, 0x12d0a, 0x10106};
const i16 c1p5c[] = {0, 0, 0, 0, 0, 0, 0, 0, 16384, 0};
const u32 c1p5f[] = {0x26d};
const CspKind c1p5[] = {{c1p5k0w, c1p5c, c1p5k0}, {c1p5k1w, c1p5c, c1p5k1}};
// chip 1, words 254 to 255
void c1p6k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[263], c.coefficient[254]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[265], c.coefficient[255]) >> 15));
  c.hist[0][0] = v1; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p6k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x107, 0x109};
void c1p6k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[263], c.coefficient[254]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[265], c.coefficient[255]) >> 14));
  c.hist[0][0] = v1; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p6k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x107, 0x10109};
void c1p6k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[263], c.coefficient[254]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[265], c.coefficient[255]) >> 13));
  c.hist[0][0] = v1; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p6k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x107, 0x20109};
void c1p6k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[263], c.coefficient[254]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[265], c.coefficient[255]) >> 11));
  c.hist[0][0] = v1; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p6k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x107, 0x30109};
void c1p6k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[263], c.coefficient[254]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[265], c.coefficient[255]) >> 15));
  c.hist[0][0] = v1; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p6k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x10107, 0x109};
void c1p6k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[263], c.coefficient[254]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[265], c.coefficient[255]) >> 14));
  c.hist[0][0] = v1; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p6k5w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x10107, 0x10109};
void c1p6k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[263], c.coefficient[254]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[265], c.coefficient[255]) >> 13));
  c.hist[0][0] = v1; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p6k6w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x10107, 0x20109};
void c1p6k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[263], c.coefficient[254]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[265], c.coefficient[255]) >> 11));
  c.hist[0][0] = v1; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p6k7w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x10107, 0x30109};
const i16 c1p6c[] = {0, 0};
const u32 c1p6f[] = {0x3};
const CspKind c1p6[] = {{c1p6k0w, c1p6c, c1p6k0}, {c1p6k1w, c1p6c, c1p6k1}, {c1p6k2w, c1p6c, c1p6k2}, {c1p6k3w, c1p6c, c1p6k3}, {c1p6k4w, c1p6c, c1p6k4}, {c1p6k5w, c1p6c, c1p6k5}, {c1p6k6w, c1p6c, c1p6k6}, {c1p6k7w, c1p6c, c1p6k7}};
// chip 1, words 256 to 258
void c1p7k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[276] = sat(b2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  const i32 v1 = wr(v0 + (mul(m[272], c.coefficient[257]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[273], c.coefficient[258]) >> 15));
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v2; c.hist[1][1] = v1; c.hist[1][2] = v0;
}
const u32 c1p7k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x13f14, 0x1110, 0x1111};
void c1p7k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[276] = sat(b2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  const i32 v1 = wr(v0 + (mul(m[272], c.coefficient[257]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[273], c.coefficient[258]) >> 14));
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v2; c.hist[1][1] = v1; c.hist[1][2] = v0;
}
const u32 c1p7k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x13f14, 0x1110, 0x11111};
void c1p7k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[276] = sat(b2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  const i32 v1 = wr(v0 + (mul(m[272], c.coefficient[257]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[273], c.coefficient[258]) >> 15));
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v2; c.hist[1][1] = v1; c.hist[1][2] = v0;
}
const u32 c1p7k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x13f14, 0x11110, 0x1111};
void c1p7k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[276] = sat(b2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  const i32 v1 = wr(v0 + (mul(m[272], c.coefficient[257]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[273], c.coefficient[258]) >> 14));
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v2; c.hist[1][1] = v1; c.hist[1][2] = v0;
}
const u32 c1p7k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x13f14, 0x11110, 0x11111};
const i16 c1p7c[] = {16384, 0, 0};
const u32 c1p7f[] = {0x6};
const CspKind c1p7[] = {{c1p7k0w, c1p7c, c1p7k0}, {c1p7k1w, c1p7c, c1p7k1}, {c1p7k2w, c1p7c, c1p7k2}, {c1p7k3w, c1p7c, c1p7k3}};
// chip 1, words 259 to 259
void c1p8k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(b0 + (mul(m[275], c.coefficient[259]) >> 15));
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][0] = v0; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p8k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x1113};
void c1p8k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(b0 + (mul(m[275], c.coefficient[259]) >> 14));
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][0] = v0; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p8k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x11113};
void c1p8k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(b0 + (mul(m[275], c.coefficient[259]) >> 13));
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][0] = v0; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p8k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x21113};
void c1p8k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(b0 + (mul(m[275], c.coefficient[259]) >> 11));
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][0] = v0; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p8k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x31113};
const i16 c1p8c[] = {0};
const u32 c1p8f[] = {0x1};
const CspKind c1p8[] = {{c1p8k0w, c1p8c, c1p8k0}, {c1p8k1w, c1p8c, c1p8k1}, {c1p8k2w, c1p8c, c1p8k2}, {c1p8k3w, c1p8c, c1p8k3}};
// chip 1, words 260 to 264
void c1p9k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[260]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[265], c.coefficient[261]) >> 14));
  const i32 s2 = m[0] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[262]) >> 14);
  const i32 v3 = wr(v2 + (mul(m[275], c.coefficient[263]) >> 14));
  const i32 s4 = m[264] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[264]) >> 15);
  c.hist[0][0] = v4; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v3; c.hist[1][1] = v3; c.hist[1][2] = v2;
}
const u32 c1p9k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c00, 0x10109, 0x13e00, 0x11113, 0x2d08};
void c1p9k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[260]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[265], c.coefficient[261]) >> 14));
  const i32 s2 = m[0] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[262]) >> 14);
  const i32 v3 = wr(v2 + (mul(m[275], c.coefficient[263]) >> 14));
  const i32 s4 = m[264] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[264]) >> 14);
  c.hist[0][0] = v4; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v3; c.hist[1][1] = v3; c.hist[1][2] = v2;
}
const u32 c1p9k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c00, 0x10109, 0x13e00, 0x11113, 0x12d08};
void c1p9k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[260]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[265], c.coefficient[261]) >> 14));
  const i32 s2 = m[0] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[262]) >> 14);
  const i32 v3 = wr(v2 + (mul(m[275], c.coefficient[263]) >> 14));
  const i32 s4 = m[264] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[264]) >> 13);
  c.hist[0][0] = v4; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v3; c.hist[1][1] = v3; c.hist[1][2] = v2;
}
const u32 c1p9k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c00, 0x10109, 0x13e00, 0x11113, 0x22d08};
void c1p9k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[260]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[265], c.coefficient[261]) >> 14));
  const i32 s2 = m[0] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[262]) >> 14);
  const i32 v3 = wr(v2 + (mul(m[275], c.coefficient[263]) >> 14));
  const i32 s4 = m[264] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[264]) >> 11);
  c.hist[0][0] = v4; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v3; c.hist[1][1] = v3; c.hist[1][2] = v2;
}
const u32 c1p9k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c00, 0x10109, 0x13e00, 0x11113, 0x32d08};
const i16 c1p9c[] = {0, 0, 0, 0, 0};
const u32 c1p9f[] = {0x1f};
const CspKind c1p9[] = {{c1p9k0w, c1p9c, c1p9k0}, {c1p9k1w, c1p9c, c1p9k1}, {c1p9k2w, c1p9c, c1p9k2}, {c1p9k3w, c1p9c, c1p9k3}};
// chip 1, words 265 to 266
void c1p10k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[262], 32767) >> 15));
  const i32 s1 = m[274] = sat(b1); const i32 v1 = wr(mul(s1, c.coefficient[266]) >> 15);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p10k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x106, 0x3f12};
void c1p10k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[262], 32767) >> 15));
  const i32 s1 = m[274] = sat(b1); const i32 v1 = wr(mul(s1, c.coefficient[266]) >> 14);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p10k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x106, 0x13f12};
void c1p10k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[262], 32767) >> 15));
  const i32 s1 = m[274] = sat(b1); const i32 v1 = wr(mul(s1, c.coefficient[266]) >> 13);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p10k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x106, 0x23f12};
void c1p10k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[262], 32767) >> 15));
  const i32 s1 = m[274] = sat(b1); const i32 v1 = wr(mul(s1, c.coefficient[266]) >> 11);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p10k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x106, 0x33f12};
const i16 c1p10c[] = {32767, 0};
const u32 c1p10f[] = {0x2};
const CspKind c1p10[] = {{c1p10k0w, c1p10c, c1p10k0}, {c1p10k1w, c1p10c, c1p10k1}, {c1p10k2w, c1p10c, c1p10k2}, {c1p10k3w, c1p10c, c1p10k3}};
// chip 1, words 267 to 286
void c1p11k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(b0 + (mul(m[272], 32767) >> 15));
  const i32 s1 = m[282] = sat(a1);
  const i32 v2 = wr(mul(0x400000, 32767) >> 14);
  const i32 s3 = m[283] = sat(v0);
  const i32 v4 = 0;
  const i32 s5 = m[0] = sat(v2); const i32 v5 = wr(mul(s5, 23) >> 15);
  const i32 v6 = wr(v5 + (mul(m[279], 32745) >> 15));
  const i32 s7 = m[0] = sat(v4); const i32 v7 = wr(mul(s7, 23) >> 15);
  const i32 v8 = wr(v7 + (mul(m[281], 32745) >> 15));
  const i32 s9 = m[278] = sat(v6);
  const i32 s10 = sat(v6); c.multiplier[0] = s10;
  const i32 s11 = m[237] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 v12 = wr(mul(m[282], (c.multiplier[0] >> 8)) >> 15);
  const i32 v13 = wr(mul(m[283], (c.multiplier[0] >> 8)) >> 15);
  const i32 s14 = m[280] = sat(v8);
  const i32 s15 = m[282] = sat(v12); const i32 v15 = wr(mul(s15, 16384) >> 15);
  const i32 s16 = m[283] = sat(v13); const i32 v16 = wr(v15 + (mul(s16, 16384) >> 15));
  const i32 v17 = wr(mul(m[282], 16384) >> 14);
  const i32 s18 = sat(v8); c.multiplier[0] = s18;
  const i32 s19 = m[0] = sat(v16); const i32 v19 = wr(mul(s19, (c.multiplier[0] >> 8)) >> 15);
  c.hist[0][0] = v17; c.hist[0][1] = v17; c.hist[0][2] = v17; c.hist[1][0] = v19; c.hist[1][1] = v8; c.hist[1][2] = v8;
}
const u32 c1p11k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x1110, 0xd1a, 0x12002, 0xf1b, 0x13002, 0x2c00, 0x117, 0x3e00, 0x1119, 0xd16, 0x786, 0x2ed, 0xc11a, 0xc11b, 0xf18, 0x2d1a, 0xd1b, 0x1211a, 0x78e, 0xdc00};
const i16 c1p11c[] = {32767, 0, 32767, 0, 0, 23, 32745, 23, 32745, 0, 0, 0, 6, 6, 0, 16384, 16384, 16384, 0, 6};
const u32 c1p11f[] = {0x0};
const CspKind c1p11[] = {{c1p11k0w, c1p11c, c1p11k0}};
// chip 1, words 287 to 290
void c1p12k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[16] = sat(a2);
  const i32 v1 = wr(mul(m[283], 16384) >> 14);
  const i32 v2 = wr(mul(0x400000, 32767) >> 14);
  const i32 s3 = m[15] = sat(b0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v2; c.hist[1][1] = v2; c.hist[1][2] = b0;
}
const u32 c1p12k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc10, 0x1211b, 0x13002, 0xe0f};
void c1p12k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[20] = sat(a2);
  const i32 v1 = wr(mul(m[283], 16384) >> 14);
  const i32 v2 = wr(mul(0x400000, 32767) >> 14);
  const i32 s3 = m[15] = sat(b0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v2; c.hist[1][1] = v2; c.hist[1][2] = b0;
}
const u32 c1p12k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc14, 0x1211b, 0x13002, 0xe0f};
void c1p12k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[24] = sat(a2);
  const i32 v1 = wr(mul(m[283], 16384) >> 14);
  const i32 v2 = wr(mul(0x400000, 32767) >> 14);
  const i32 s3 = m[15] = sat(b0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v2; c.hist[1][1] = v2; c.hist[1][2] = b0;
}
const u32 c1p12k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc18, 0x1211b, 0x13002, 0xe0f};
void c1p12k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[28] = sat(a2);
  const i32 v1 = wr(mul(m[283], 16384) >> 14);
  const i32 v2 = wr(mul(0x400000, 32767) >> 14);
  const i32 s3 = m[15] = sat(b0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v2; c.hist[1][1] = v2; c.hist[1][2] = b0;
}
const u32 c1p12k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc1c, 0x1211b, 0x13002, 0xe0f};
void c1p12k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[32] = sat(a2);
  const i32 v1 = wr(mul(m[283], 16384) >> 14);
  const i32 v2 = wr(mul(0x400000, 32767) >> 14);
  const i32 s3 = m[15] = sat(b0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v2; c.hist[1][1] = v2; c.hist[1][2] = b0;
}
const u32 c1p12k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc20, 0x1211b, 0x13002, 0xe0f};
const i16 c1p12c[] = {0, 16384, 32767, 0};
const u32 c1p12f[] = {0x0};
const CspKind c1p12[] = {{c1p12k0w, c1p12c, c1p12k0}, {c1p12k1w, c1p12c, c1p12k1}, {c1p12k2w, c1p12c, c1p12k2}, {c1p12k3w, c1p12c, c1p12k3}, {c1p12k4w, c1p12c, c1p12k4}};
// chip 1, words 291 to 291
void c1p13k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[18] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p13k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc12};
void c1p13k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[22] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p13k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc16};
void c1p13k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[26] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p13k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc1a};
void c1p13k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[30] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p13k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc1e};
void c1p13k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[33] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p13k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc21};
void c1p13k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[37] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p13k5w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc25};
const i16 c1p13c[] = {0};
const u32 c1p13f[] = {0x0};
const CspKind c1p13[] = {{c1p13k0w, c1p13c, c1p13k0}, {c1p13k1w, c1p13c, c1p13k1}, {c1p13k2w, c1p13c, c1p13k2}, {c1p13k3w, c1p13c, c1p13k3}, {c1p13k4w, c1p13c, c1p13k4}, {c1p13k5w, c1p13c, c1p13k5}};
// chip 1, words 292 to 316
void c1p14k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(b2); const i32 v0 = wr(mul(s0, 23) >> 15);
  const i32 v1 = wr(v0 + (mul(m[79], 32745) >> 15));
  const i32 s4 = sat(v1); c.multiplier[0] = s4;
  const i32 v5 = wr(mul(m[17], (c.multiplier[0] >> 8)) >> 15);
  const i32 v6 = wr(mul(m[19], (c.multiplier[0] >> 8)) >> 15);
  const i32 s7 = m[78] = sat(v1);
  const i32 s8 = m[0] = sat(v5); const i32 v8 = wr(mul(s8, 32704) >> 15);
  const i32 v9 = wr(v8 + (mul(m[43], 16384) >> 14));
  const i32 s10 = m[0] = sat(v6); const i32 v10 = wr(mul(s10, 32704) >> 15);
  const i32 v11 = wr(v10 + (mul(m[61], 16384) >> 14));
  const i32 s12 = m[44] = sat(v9); const i32 v12 = wr(mul(s12, -128) >> 15);
  const i32 v13 = wr(v12 + (mul(m[43], 16384) >> 14));
  const i32 s14 = m[62] = sat(v11); const i32 v14 = wr(mul(s14, -128) >> 15);
  const i32 v15 = wr(v14 + (mul(m[61], 16384) >> 14));
  const i32 s16 = m[42] = sat(v13);
  const i32 v17 = wr(mul(m[44], c.coefficient[309]) >> 15);
  const i32 v18 = wr(v17 + (mul(m[45], c.coefficient[310]) >> 15));
  const i32 v19 = wr(v18 + (mul(m[47], c.coefficient[311]) >> 15));
  const i32 s20 = m[238] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s21 = m[60] = sat(v15);
  const i32 v22 = wr(mul(m[62], c.coefficient[314]) >> 15);
  const i32 v23 = wr(v22 + (mul(m[63], c.coefficient[315]) >> 15));
  const i32 v24 = wr(v23 + (mul(m[65], c.coefficient[316]) >> 15));
  c.hist[0][0] = v19; c.hist[0][1] = v19; c.hist[0][2] = v19; c.hist[1][0] = v24; c.hist[1][1] = v23; c.hist[1][2] = v22;
}
const u32 c1p14k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x43e00, 0x4104f, 0, 0, 0x78e, 0xc011, 0xd013, 0xe4e, 0x2c00, 0x1002b, 0x3e00, 0x1103d, 0x2c2c, 0x1002b, 0x3e3e, 0x1103d, 0xc2a, 0x202c, 0x2d, 0x2f, 0x2ee, 0xe3c, 0x303e, 0x103f, 0x1041};
void c1p14k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(b2); const i32 v0 = wr(mul(s0, 23) >> 15);
  const i32 v1 = wr(v0 + (mul(m[79], 32745) >> 15));
  const i32 s4 = sat(v1); c.multiplier[0] = s4;
  const i32 v5 = wr(mul(m[17], (c.multiplier[0] >> 8)) >> 15);
  const i32 v6 = wr(mul(m[19], (c.multiplier[0] >> 8)) >> 15);
  const i32 s7 = m[78] = sat(v1);
  const i32 s8 = m[0] = sat(v5); const i32 v8 = wr(mul(s8, 32704) >> 15);
  const i32 v9 = wr(v8 + (mul(m[43], 16384) >> 14));
  const i32 s10 = m[0] = sat(v6); const i32 v10 = wr(mul(s10, 32704) >> 15);
  const i32 v11 = wr(v10 + (mul(m[61], 16384) >> 14));
  const i32 s12 = m[44] = sat(v9); const i32 v12 = wr(mul(s12, -128) >> 15);
  const i32 v13 = wr(v12 + (mul(m[43], 16384) >> 14));
  const i32 s14 = m[62] = sat(v11); const i32 v14 = wr(mul(s14, -128) >> 15);
  const i32 v15 = wr(v14 + (mul(m[61], 16384) >> 14));
  const i32 s16 = m[42] = sat(v13);
  const i32 v17 = wr(mul(m[44], c.coefficient[309]) >> 14);
  const i32 v18 = wr(v17 + (mul(m[45], c.coefficient[310]) >> 15));
  const i32 v19 = wr(v18 + (mul(m[47], c.coefficient[311]) >> 15));
  const i32 s20 = m[238] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s21 = m[60] = sat(v15);
  const i32 v22 = wr(mul(m[62], c.coefficient[314]) >> 14);
  const i32 v23 = wr(v22 + (mul(m[63], c.coefficient[315]) >> 15));
  const i32 v24 = wr(v23 + (mul(m[65], c.coefficient[316]) >> 15));
  c.hist[0][0] = v19; c.hist[0][1] = v19; c.hist[0][2] = v19; c.hist[1][0] = v24; c.hist[1][1] = v23; c.hist[1][2] = v22;
}
const u32 c1p14k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x43e00, 0x4104f, 0, 0, 0x78e, 0xc011, 0xd013, 0xe4e, 0x2c00, 0x1002b, 0x3e00, 0x1103d, 0x2c2c, 0x1002b, 0x3e3e, 0x1103d, 0xc2a, 0x1202c, 0x2d, 0x2f, 0x2ee, 0xe3c, 0x1303e, 0x103f, 0x1041};
const i16 c1p14c[] = {23, 32745, 0, 0, 0, 6, 6, 0, 32704, 16384, 32704, 16384, -128, 16384, -128, 16384, 0, 0, 0, 0, 0, 0, 0, 0, 0};
const u32 c1p14f[] = {0x1ce0000};
const CspKind c1p14[] = {{c1p14k0w, c1p14c, c1p14k0}, {c1p14k1w, c1p14c, c1p14k1}};
// chip 1, words 317 to 326
void c1p15k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[46] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[317]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[47], c.coefficient[318]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[49], c.coefficient[319]) >> 15));
  const i32 s3 = m[64] = sat(b0); const i32 v3 = wr(mul(s3, c.coefficient[320]) >> 15);
  const i32 v4 = wr(v3 + (mul(m[65], c.coefficient[321]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[67], c.coefficient[322]) >> 15));
  const i32 s6 = m[48] = sat(v2); const i32 v6 = wr(mul(s6, c.coefficient[323]) >> 14);
  const i32 v7 = wr(v6 + (mul(m[49], c.coefficient[324]) >> 15));
  const i32 s8 = m[66] = sat(v5); const i32 v8 = wr(mul(s8, c.coefficient[325]) >> 14);
  const i32 v9 = wr(v8 + (mul(m[67], c.coefficient[326]) >> 15));
  c.hist[0][0] = v7; c.hist[0][1] = v7; c.hist[0][2] = v7; c.hist[1][0] = v9; c.hist[1][1] = v8; c.hist[1][2] = v5;
}
const u32 c1p15k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2c2e, 0x2f, 0x31, 0x3e40, 0x1041, 0x1043, 0x12c30, 0x31, 0x13e42, 0x1043};
void c1p15k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[46] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[317]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[47], c.coefficient[318]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[49], c.coefficient[319]) >> 15));
  const i32 s3 = m[64] = sat(b0); const i32 v3 = wr(mul(s3, c.coefficient[320]) >> 15);
  const i32 v4 = wr(v3 + (mul(m[65], c.coefficient[321]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[67], c.coefficient[322]) >> 15));
  const i32 s6 = m[48] = sat(v2); const i32 v6 = wr(mul(s6, c.coefficient[323]) >> 14);
  const i32 v7 = wr(v6 + (mul(m[49], c.coefficient[324]) >> 14));
  const i32 s8 = m[66] = sat(v5); const i32 v8 = wr(mul(s8, c.coefficient[325]) >> 14);
  const i32 v9 = wr(v8 + (mul(m[67], c.coefficient[326]) >> 14));
  c.hist[0][0] = v7; c.hist[0][1] = v7; c.hist[0][2] = v7; c.hist[1][0] = v9; c.hist[1][1] = v8; c.hist[1][2] = v5;
}
const u32 c1p15k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2c2e, 0x2f, 0x31, 0x3e40, 0x1041, 0x1043, 0x12c30, 0x10031, 0x13e42, 0x11043};
void c1p15k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[46] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[317]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[47], c.coefficient[318]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[49], c.coefficient[319]) >> 15));
  const i32 s3 = m[64] = sat(b0); const i32 v3 = wr(mul(s3, c.coefficient[320]) >> 14);
  const i32 v4 = wr(v3 + (mul(m[65], c.coefficient[321]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[67], c.coefficient[322]) >> 15));
  const i32 s6 = m[48] = sat(v2); const i32 v6 = wr(mul(s6, c.coefficient[323]) >> 15);
  const i32 v7 = wr(v6 + (mul(m[49], c.coefficient[324]) >> 15));
  const i32 s8 = m[66] = sat(v5); const i32 v8 = wr(mul(s8, c.coefficient[325]) >> 15);
  const i32 v9 = wr(v8 + (mul(m[67], c.coefficient[326]) >> 15));
  c.hist[0][0] = v7; c.hist[0][1] = v7; c.hist[0][2] = v7; c.hist[1][0] = v9; c.hist[1][1] = v8; c.hist[1][2] = v5;
}
const u32 c1p15k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c2e, 0x2f, 0x31, 0x13e40, 0x1041, 0x1043, 0x2c30, 0x31, 0x3e42, 0x1043};
void c1p15k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[46] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[317]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[47], c.coefficient[318]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[49], c.coefficient[319]) >> 15));
  const i32 s3 = m[64] = sat(b0); const i32 v3 = wr(mul(s3, c.coefficient[320]) >> 14);
  const i32 v4 = wr(v3 + (mul(m[65], c.coefficient[321]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[67], c.coefficient[322]) >> 15));
  const i32 s6 = m[48] = sat(v2); const i32 v6 = wr(mul(s6, c.coefficient[323]) >> 14);
  const i32 v7 = wr(v6 + (mul(m[49], c.coefficient[324]) >> 15));
  const i32 s8 = m[66] = sat(v5); const i32 v8 = wr(mul(s8, c.coefficient[325]) >> 14);
  const i32 v9 = wr(v8 + (mul(m[67], c.coefficient[326]) >> 15));
  c.hist[0][0] = v7; c.hist[0][1] = v7; c.hist[0][2] = v7; c.hist[1][0] = v9; c.hist[1][1] = v8; c.hist[1][2] = v5;
}
const u32 c1p15k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c2e, 0x2f, 0x31, 0x13e40, 0x1041, 0x1043, 0x12c30, 0x31, 0x13e42, 0x1043};
const i16 c1p15c[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
const u32 c1p15f[] = {0x3ff};
const CspKind c1p15[] = {{c1p15k0w, c1p15c, c1p15k0}, {c1p15k1w, c1p15c, c1p15k1}, {c1p15k2w, c1p15c, c1p15k2}, {c1p15k3w, c1p15c, c1p15k3}};
// chip 1, words 327 to 346
void c1p16k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[50] = sat(a2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  const i32 v1 = wr(v0 + (mul(m[51], c.coefficient[328]) >> 15));
  const i32 s2 = m[68] = sat(b0); const i32 v2 = wr(mul(s2, 16384) >> 14);
  const i32 v3 = wr(v2 + (mul(m[69], c.coefficient[330]) >> 15));
  const i32 s4 = m[0] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[331]) >> 15);
  const i32 s6 = m[0] = sat(v3); const i32 v6 = wr(mul(s6, c.coefficient[333]) >> 15);
  const i32 s7 = m[0] = sat(v4); const i32 v7 = wr(mul(s7, 16384) >> 11);
  const i32 s9 = m[0] = sat(v6); const i32 v9 = wr(mul(s9, 16384) >> 11);
  const i32 s10 = m[0] = sat(v7); const i32 v10 = wr(mul(s10, 16384) >> 11);
  const i32 s12 = m[0] = sat(v9); const i32 v12 = wr(mul(s12, 16384) >> 11);
  const i32 s13 = m[36] = sat(v10); const i32 v13 = wr(mul(s13, 16384) >> 11);
  const i32 s14 = m[239] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s15 = m[38] = sat(v12); const i32 v15 = wr(mul(s15, 16384) >> 11);
  const i32 s16 = m[37] = sat(v13);
  const i32 v17 = wr(mul(m[36], c.coefficient[344]) >> 15);
  const i32 s18 = m[39] = sat(v15);
  const i32 v19 = wr(mul(m[38], c.coefficient[346]) >> 15);
  c.hist[0][0] = v17; c.hist[0][1] = v17; c.hist[0][2] = v17; c.hist[1][0] = v19; c.hist[1][1] = v15; c.hist[1][2] = v15;
}
const u32 c1p16k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c32, 0x33, 0x13e44, 0x1045, 0x2c00, 0, 0x43e00, 0x32c00, 0, 0x73e00, 0x32c00, 0, 0x33e00, 0x32c24, 0x2ef, 0x33e26, 0xc25, 0x2024, 0xe27, 0x3026};
void c1p16k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[50] = sat(a2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  const i32 v1 = wr(v0 + (mul(m[51], c.coefficient[328]) >> 15));
  const i32 s2 = m[68] = sat(b0); const i32 v2 = wr(mul(s2, 16384) >> 14);
  const i32 v3 = wr(v2 + (mul(m[69], c.coefficient[330]) >> 15));
  const i32 s4 = m[0] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[331]) >> 15);
  const i32 s6 = m[0] = sat(v3); const i32 v6 = wr(mul(s6, c.coefficient[333]) >> 15);
  const i32 s7 = m[0] = sat(v4); const i32 v7 = wr(mul(s7, 16384) >> 11);
  const i32 s9 = m[0] = sat(v6); const i32 v9 = wr(mul(s9, 16384) >> 11);
  const i32 s10 = m[0] = sat(v7); const i32 v10 = wr(mul(s10, 16384) >> 11);
  const i32 s12 = m[0] = sat(v9); const i32 v12 = wr(mul(s12, 16384) >> 11);
  const i32 s13 = m[36] = sat(v10); const i32 v13 = wr(mul(s13, 16384) >> 11);
  const i32 s14 = m[239] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s15 = m[38] = sat(v12); const i32 v15 = wr(mul(s15, 16384) >> 11);
  const i32 s16 = m[37] = sat(v13);
  const i32 v17 = wr(mul(m[37], c.coefficient[344]) >> 15);
  const i32 s18 = m[39] = sat(v15);
  const i32 v19 = wr(mul(m[39], c.coefficient[346]) >> 15);
  c.hist[0][0] = v17; c.hist[0][1] = v17; c.hist[0][2] = v17; c.hist[1][0] = v19; c.hist[1][1] = v15; c.hist[1][2] = v15;
}
const u32 c1p16k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c32, 0x33, 0x13e44, 0x1045, 0x2c00, 0, 0x43e00, 0x32c00, 0, 0x73e00, 0x32c00, 0, 0x33e00, 0x32c24, 0x2ef, 0x33e26, 0xc25, 0x2025, 0xe27, 0x3027};
const i16 c1p16c[] = {16384, 0, 16384, 0, 0, 0, 0, 16384, 0, 16384, 16384, 0, 16384, 16384, 0, 16384, 0, 0, 0, 0};
const u32 c1p16f[] = {0xa005a};
const CspKind c1p16[] = {{c1p16k0w, c1p16c, c1p16k0}, {c1p16k1w, c1p16c, c1p16k1}};
// chip 1, words 347 to 357
void c1p17k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[52] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[347]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[53], c.coefficient[348]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[55], c.coefficient[349]) >> 15));
  const i32 s3 = m[70] = sat(b0); const i32 v3 = wr(mul(s3, c.coefficient[350]) >> 15);
  const i32 v4 = wr(v3 + (mul(m[71], c.coefficient[351]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[73], c.coefficient[352]) >> 15));
  const i32 s6 = m[54] = sat(v2); const i32 v6 = wr(mul(s6, c.coefficient[353]) >> 15);
  const i32 v7 = wr(v6 + (mul(m[55], c.coefficient[354]) >> 15));
  const i32 v8 = wr(v7 + (mul(m[57], c.coefficient[355]) >> 15));
  const i32 s9 = m[72] = sat(v5); const i32 v9 = wr(mul(s9, c.coefficient[356]) >> 15);
  const i32 v10 = wr(v9 + (mul(m[73], c.coefficient[357]) >> 15));
  c.hist[0][0] = v8; c.hist[0][1] = v8; c.hist[0][2] = v8; c.hist[1][0] = v10; c.hist[1][1] = v9; c.hist[1][2] = v5;
}
const u32 c1p17k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2c34, 0x35, 0x37, 0x3e46, 0x1047, 0x1049, 0x2c36, 0x37, 0x39, 0x3e48, 0x1049};
void c1p17k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[52] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[347]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[53], c.coefficient[348]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[55], c.coefficient[349]) >> 15));
  const i32 s3 = m[70] = sat(b0); const i32 v3 = wr(mul(s3, c.coefficient[350]) >> 15);
  const i32 v4 = wr(v3 + (mul(m[71], c.coefficient[351]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[73], c.coefficient[352]) >> 15));
  const i32 s6 = m[54] = sat(v2); const i32 v6 = wr(mul(s6, c.coefficient[353]) >> 14);
  const i32 v7 = wr(v6 + (mul(m[55], c.coefficient[354]) >> 15));
  const i32 v8 = wr(v7 + (mul(m[57], c.coefficient[355]) >> 15));
  const i32 s9 = m[72] = sat(v5); const i32 v9 = wr(mul(s9, c.coefficient[356]) >> 14);
  const i32 v10 = wr(v9 + (mul(m[73], c.coefficient[357]) >> 15));
  c.hist[0][0] = v8; c.hist[0][1] = v8; c.hist[0][2] = v8; c.hist[1][0] = v10; c.hist[1][1] = v9; c.hist[1][2] = v5;
}
const u32 c1p17k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2c34, 0x35, 0x37, 0x3e46, 0x1047, 0x1049, 0x12c36, 0x37, 0x39, 0x13e48, 0x1049};
void c1p17k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[52] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[347]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[53], c.coefficient[348]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[55], c.coefficient[349]) >> 15));
  const i32 s3 = m[70] = sat(b0); const i32 v3 = wr(mul(s3, c.coefficient[350]) >> 14);
  const i32 v4 = wr(v3 + (mul(m[71], c.coefficient[351]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[73], c.coefficient[352]) >> 15));
  const i32 s6 = m[54] = sat(v2); const i32 v6 = wr(mul(s6, c.coefficient[353]) >> 14);
  const i32 v7 = wr(v6 + (mul(m[55], c.coefficient[354]) >> 15));
  const i32 v8 = wr(v7 + (mul(m[57], c.coefficient[355]) >> 15));
  const i32 s9 = m[72] = sat(v5); const i32 v9 = wr(mul(s9, c.coefficient[356]) >> 14);
  const i32 v10 = wr(v9 + (mul(m[73], c.coefficient[357]) >> 15));
  c.hist[0][0] = v8; c.hist[0][1] = v8; c.hist[0][2] = v8; c.hist[1][0] = v10; c.hist[1][1] = v9; c.hist[1][2] = v5;
}
const u32 c1p17k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c34, 0x35, 0x37, 0x13e46, 0x1047, 0x1049, 0x12c36, 0x37, 0x39, 0x13e48, 0x1049};
void c1p17k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[52] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[347]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[53], c.coefficient[348]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[55], c.coefficient[349]) >> 15));
  const i32 s3 = m[70] = sat(b0); const i32 v3 = wr(mul(s3, c.coefficient[350]) >> 14);
  const i32 v4 = wr(v3 + (mul(m[71], c.coefficient[351]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[73], c.coefficient[352]) >> 15));
  const i32 s6 = m[54] = sat(v2); const i32 v6 = wr(mul(s6, c.coefficient[353]) >> 13);
  const i32 v7 = wr(v6 + (mul(m[55], c.coefficient[354]) >> 13));
  const i32 v8 = wr(v7 + (mul(m[57], c.coefficient[355]) >> 15));
  const i32 s9 = m[72] = sat(v5); const i32 v9 = wr(mul(s9, c.coefficient[356]) >> 13);
  const i32 v10 = wr(v9 + (mul(m[73], c.coefficient[357]) >> 13));
  c.hist[0][0] = v8; c.hist[0][1] = v8; c.hist[0][2] = v8; c.hist[1][0] = v10; c.hist[1][1] = v9; c.hist[1][2] = v5;
}
const u32 c1p17k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c34, 0x35, 0x37, 0x13e46, 0x1047, 0x1049, 0x22c36, 0x20037, 0x39, 0x23e48, 0x21049};
void c1p17k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[52] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[347]) >> 13);
  const i32 v1 = wr(v0 + (mul(m[53], c.coefficient[348]) >> 13));
  const i32 v2 = wr(v1 + (mul(m[55], c.coefficient[349]) >> 15));
  const i32 s3 = m[70] = sat(b0); const i32 v3 = wr(mul(s3, c.coefficient[350]) >> 13);
  const i32 v4 = wr(v3 + (mul(m[71], c.coefficient[351]) >> 13));
  const i32 v5 = wr(v4 + (mul(m[73], c.coefficient[352]) >> 15));
  const i32 s6 = m[54] = sat(v2); const i32 v6 = wr(mul(s6, c.coefficient[353]) >> 14);
  const i32 v7 = wr(v6 + (mul(m[55], c.coefficient[354]) >> 15));
  const i32 v8 = wr(v7 + (mul(m[57], c.coefficient[355]) >> 15));
  const i32 s9 = m[72] = sat(v5); const i32 v9 = wr(mul(s9, c.coefficient[356]) >> 14);
  const i32 v10 = wr(v9 + (mul(m[73], c.coefficient[357]) >> 15));
  c.hist[0][0] = v8; c.hist[0][1] = v8; c.hist[0][2] = v8; c.hist[1][0] = v10; c.hist[1][1] = v9; c.hist[1][2] = v5;
}
const u32 c1p17k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x22c34, 0x20035, 0x37, 0x23e46, 0x21047, 0x1049, 0x12c36, 0x37, 0x39, 0x13e48, 0x1049};
const i16 c1p17c[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
const u32 c1p17f[] = {0x7ff};
const CspKind c1p17[] = {{c1p17k0w, c1p17c, c1p17k0}, {c1p17k1w, c1p17c, c1p17k1}, {c1p17k2w, c1p17c, c1p17k2}, {c1p17k3w, c1p17c, c1p17k3}, {c1p17k4w, c1p17c, c1p17k4}};
// chip 1, words 358 to 367
void c1p18k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(b0 + (mul(m[75], c.coefficient[358]) >> 15));
  const i32 s1 = m[56] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[359]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[57], c.coefficient[360]) >> 15));
  const i32 v3 = wr(v2 + (mul(m[59], c.coefficient[361]) >> 15));
  const i32 s4 = m[74] = sat(v0); const i32 v4 = wr(mul(s4, c.coefficient[362]) >> 15);
  const i32 v5 = wr(v4 + (mul(m[75], c.coefficient[363]) >> 15));
  const i32 v6 = wr(v5 + (mul(m[77], c.coefficient[364]) >> 15));
  const i32 s7 = m[58] = sat(v3); const i32 v7 = wr(mul(s7, (c.multiplier[0] >> 8)) >> 15);
  const i32 s9 = m[76] = sat(v6); const i32 v9 = wr(mul(s9, (c.multiplier[0] >> 8)) >> 15);
  c.hist[0][0] = v7; c.hist[0][1] = v7; c.hist[0][2] = v7; c.hist[1][0] = v9; c.hist[1][1] = v6; c.hist[1][2] = v6;
}
const u32 c1p18k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x104b, 0x2c38, 0x39, 0x3b, 0x3e4a, 0x104b, 0x104d, 0xcc3a, 0, 0xde4c};
void c1p18k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(b0 + (mul(m[75], c.coefficient[358]) >> 15));
  const i32 s1 = m[56] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[359]) >> 14);
  const i32 v2 = wr(v1 + (mul(m[57], c.coefficient[360]) >> 15));
  const i32 v3 = wr(v2 + (mul(m[59], c.coefficient[361]) >> 15));
  const i32 s4 = m[74] = sat(v0); const i32 v4 = wr(mul(s4, c.coefficient[362]) >> 14);
  const i32 v5 = wr(v4 + (mul(m[75], c.coefficient[363]) >> 15));
  const i32 v6 = wr(v5 + (mul(m[77], c.coefficient[364]) >> 15));
  const i32 s7 = m[58] = sat(v3); const i32 v7 = wr(mul(s7, (c.multiplier[0] >> 8)) >> 15);
  const i32 s9 = m[76] = sat(v6); const i32 v9 = wr(mul(s9, (c.multiplier[0] >> 8)) >> 15);
  c.hist[0][0] = v7; c.hist[0][1] = v7; c.hist[0][2] = v7; c.hist[1][0] = v9; c.hist[1][1] = v6; c.hist[1][2] = v6;
}
const u32 c1p18k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x104b, 0x12c38, 0x39, 0x3b, 0x13e4a, 0x104b, 0x104d, 0xcc3a, 0, 0xde4c};
const i16 c1p18c[] = {0, 0, 0, 0, 0, 0, 0, 6, 0, 6};
const u32 c1p18f[] = {0x7f};
const CspKind c1p18[] = {{c1p18k0w, c1p18c, c1p18k0}, {c1p18k1w, c1p18c, c1p18k1}};
// chip 1, words 368 to 369
void c1p19k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[15] = sat(a2);
  const i32 s1 = m[240] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p19k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc0f, 0x2f0};
void c1p19k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[20] = sat(a2);
  const i32 s1 = m[240] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p19k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc14, 0x2f0};
void c1p19k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[24] = sat(a2);
  const i32 s1 = m[240] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p19k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc18, 0x2f0};
void c1p19k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[28] = sat(a2);
  const i32 s1 = m[240] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p19k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc1c, 0x2f0};
void c1p19k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[32] = sat(a2);
  const i32 s1 = m[240] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p19k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc20, 0x2f0};
const i16 c1p19c[] = {0, 0};
const u32 c1p19f[] = {0x0};
const CspKind c1p19[] = {{c1p19k0w, c1p19c, c1p19k0}, {c1p19k1w, c1p19c, c1p19k1}, {c1p19k2w, c1p19c, c1p19k2}, {c1p19k3w, c1p19c, c1p19k3}, {c1p19k4w, c1p19c, c1p19k4}};
// chip 1, words 370 to 371
void c1p20k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[21], 32767) >> 15);
  const i32 s1 = m[15] = sat(b1);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p20k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2015, 0xe0f};
void c1p20k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[21], 32767) >> 15);
  const i32 s1 = m[22] = sat(b1);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p20k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2015, 0xe16};
void c1p20k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[21], 32767) >> 15);
  const i32 s1 = m[26] = sat(b1);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p20k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2015, 0xe1a};
void c1p20k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[21], 32767) >> 15);
  const i32 s1 = m[30] = sat(b1);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p20k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2015, 0xe1e};
void c1p20k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[21], 32767) >> 15);
  const i32 s1 = m[33] = sat(b1);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p20k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2015, 0xe21};
const i16 c1p20c[] = {32767, 0};
const u32 c1p20f[] = {0x0};
const CspKind c1p20[] = {{c1p20k0w, c1p20c, c1p20k0}, {c1p20k1w, c1p20c, c1p20k1}, {c1p20k2w, c1p20c, c1p20k2}, {c1p20k3w, c1p20c, c1p20k3}, {c1p20k4w, c1p20c, c1p20k4}};
// chip 1, words 372 to 407
void c1p21k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[23], 32767) >> 15);
  const i32 s1 = m[0] = sat(a1); const i32 v1 = wr(mul(s1, 32704) >> 15);
  const i32 v2 = wr(v1 + (mul(m[81], 16384) >> 14));
  const i32 s3 = m[0] = sat(v0); const i32 v3 = wr(mul(s3, 32704) >> 15);
  const i32 v4 = wr(v3 + (mul(m[91], 16384) >> 14));
  const i32 s5 = m[82] = sat(v2); const i32 v5 = wr(mul(s5, -128) >> 15);
  const i32 v6 = wr(v5 + (mul(m[81], 16384) >> 14));
  const i32 s7 = m[92] = sat(v4); const i32 v7 = wr(mul(s7, -128) >> 15);
  const i32 v8 = wr(v7 + (mul(m[91], 16384) >> 14));
  const i32 s9 = m[80] = sat(v6);
  const i32 v10 = wr(mul(m[82], 22513) >> 15);
  const i32 v11 = wr(v10 + (mul(m[83], -22513) >> 15));
  const i32 v12 = wr(v11 + (mul(m[85], 12258) >> 15));
  const i32 s13 = m[90] = sat(v8);
  const i32 v14 = wr(mul(m[92], 22513) >> 15);
  const i32 v15 = wr(v14 + (mul(m[93], -22513) >> 15));
  const i32 v16 = wr(v15 + (mul(m[95], 12258) >> 15));
  const i32 s17 = m[84] = sat(v12); const i32 v17 = wr(mul(s17, c.coefficient[389]) >> 15);
  const i32 s19 = m[94] = sat(v16); const i32 v19 = wr(mul(s19, c.coefficient[391]) >> 15);
  const i32 s20 = m[0] = sat(v17); const i32 v20 = wr(mul(s20, 16384) >> 11);
  const i32 s22 = m[0] = sat(v19); const i32 v22 = wr(mul(s22, 16384) >> 11);
  const i32 s23 = m[0] = sat(v20); const i32 v23 = wr(mul(s23, 16384) >> 11);
  const i32 s25 = m[0] = sat(v22); const i32 v25 = wr(mul(s25, 16384) >> 11);
  const i32 s26 = m[86] = sat(v23); const i32 v26 = wr(mul(s26, 12181) >> 15);
  const i32 v27 = wr(v26 + (mul(m[87], 12181) >> 15));
  const i32 v28 = wr(v27 + (mul(m[89], 8406) >> 15));
  const i32 s29 = m[96] = sat(v25); const i32 v29 = wr(mul(s29, 12181) >> 15);
  const i32 v30 = wr(v29 + (mul(m[97], 12181) >> 15));
  const i32 v31 = wr(v30 + (mul(m[99], 8406) >> 15));
  const i32 s32 = m[88] = sat(v28); const i32 v32 = wr(mul(s32, c.coefficient[404]) >> 15);
  const i32 v33 = wr(v32 + (mul(m[82], 32767) >> 15));
  const i32 s34 = m[98] = sat(v31); const i32 v34 = wr(mul(s34, c.coefficient[406]) >> 15);
  const i32 v35 = wr(v34 + (mul(m[92], 32767) >> 15));
  c.hist[0][0] = v33; c.hist[0][1] = v33; c.hist[0][2] = v33; c.hist[1][0] = v35; c.hist[1][1] = v34; c.hist[1][2] = v31;
}
const u32 c1p21k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x3017, 0x2c00, 0x10051, 0x3e00, 0x1105b, 0x2c52, 0x10051, 0x3e5c, 0x1105b, 0xc50, 0x2052, 0x53, 0x55, 0xe5a, 0x305c, 0x105d, 0x4105f, 0x2c54, 0, 0x43e5e, 0x32c00, 0, 0x73e00, 0x32c00, 0, 0x33e00, 0x2c56, 0x57, 0x59, 0x3e60, 0x1061, 0x1063, 0x2c58, 0x52, 0x3e62, 0x105c};
const i16 c1p21c[] = {32767, 32704, 16384, 32704, 16384, -128, 16384, -128, 16384, 0, 22513, -22513, 12258, 0, 22513, -22513, 12258, 0, 0, 0, 16384, 0, 16384, 16384, 0, 16384, 12181, 12181, 8406, 12181, 12181, 8406, 0, 32767, 0, 32767};
const u32 c1p21f[] = {0xa0000, 0x5};
const CspKind c1p21[] = {{c1p21k0w, c1p21c, c1p21k0}};
// chip 1, words 408 to 408
void c1p22k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[15] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p22k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc0f};
void c1p22k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[16] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p22k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc10};
void c1p22k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[24] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p22k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc18};
void c1p22k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[28] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p22k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc1c};
void c1p22k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[32] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p22k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc20};
const i16 c1p22c[] = {0};
const u32 c1p22f[] = {0x0};
const CspKind c1p22[] = {{c1p22k0w, c1p22c, c1p22k0}, {c1p22k1w, c1p22c, c1p22k1}, {c1p22k2w, c1p22c, c1p22k2}, {c1p22k3w, c1p22c, c1p22k3}, {c1p22k4w, c1p22c, c1p22k4}};
// chip 1, words 409 to 410
void c1p23k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[25], 32767) >> 15);
  const i32 s1 = m[15] = sat(b1);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p23k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2019, 0xe0f};
void c1p23k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[25], 32767) >> 15);
  const i32 s1 = m[18] = sat(b1);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p23k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2019, 0xe12};
void c1p23k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[25], 32767) >> 15);
  const i32 s1 = m[26] = sat(b1);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p23k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2019, 0xe1a};
void c1p23k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[25], 32767) >> 15);
  const i32 s1 = m[30] = sat(b1);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p23k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2019, 0xe1e};
void c1p23k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[25], 32767) >> 15);
  const i32 s1 = m[33] = sat(b1);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p23k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2019, 0xe21};
const i16 c1p23c[] = {32767, 0};
const u32 c1p23f[] = {0x0};
const CspKind c1p23[] = {{c1p23k0w, c1p23c, c1p23k0}, {c1p23k1w, c1p23c, c1p23k1}, {c1p23k2w, c1p23c, c1p23k2}, {c1p23k3w, c1p23c, c1p23k3}, {c1p23k4w, c1p23c, c1p23k4}};
// chip 1, words 411 to 439
void c1p24k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[27], 32767) >> 15);
  const i32 s1 = m[241] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s2 = m[282] = sat(a0); const i32 v2 = wr(mul(s2, 32704) >> 15);
  const i32 v3 = wr(v2 + (mul(m[121], 16384) >> 14));
  const i32 s4 = m[283] = sat(v0); const i32 v4 = wr(mul(s4, 32704) >> 15);
  const i32 v5 = wr(v4 + (mul(m[147], 16384) >> 14));
  const i32 s6 = m[152] = sat(v3); const i32 v6 = wr(mul(s6, -128) >> 15);
  const i32 v7 = wr(v6 + (mul(m[121], 16384) >> 14));
  const i32 s8 = m[153] = sat(v5); const i32 v8 = wr(mul(s8, -128) >> 15);
  const i32 v9 = wr(v8 + (mul(m[147], 16384) >> 14));
  const i32 s10 = m[120] = sat(v7);
  const i32 v11 = wr(mul(m[156], 16384) >> 14);
  const i32 v12 = wr(v11 + (mul(0x8000, c.coefficient[423]) >> 15));
  const i32 s13 = m[146] = sat(v9);
  const i32 s15 = m[155] = nar(v12); const i32 v15 = wr(absolute(s15, 16384) >> 14);
  const i32 s18 = m[0] = sat(v15); const i32 v18 = wr(mul(s18, c.coefficient[429]) >> 15);
  const i32 v19 = wr(v18 + (mul(0x400000, c.coefficient[430]) >> 14));
  const i32 s22 = m[0] = sat(v19); const i32 v22 = wr(mul(s22, 29491) >> 15);
  const i32 s25 = m[0] = sat(v22); const i32 v25 = wr(mul(s25, 16384) >> 14);
  const i32 s26 = sat(v22); c.multiplier[0] = s26;
  const i32 v27 = wr(mul(m[0], (c.multiplier[0] >> 8)) >> 15);
  const i32 s28 = sat(v25); c.multiplier[1] = s28;
  c.hist[0][0] = v27; c.hist[0][1] = v27; c.hist[0][2] = v25; c.hist[1][0] = v9; c.hist[1][1] = v9; c.hist[1][2] = v9;
}
const u32 c1p24k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x301b, 0x2f1, 0x2d1a, 0x10079, 0x3f1b, 0x11093, 0x2c98, 0x10079, 0x3e99, 0x11093, 0xc78, 0x1209c, 0x40001, 0xe92, 0x40000, 0x5889b, 0, 0, 0x42c00, 0x50002, 0, 0x40000, 0x42c00, 0, 0, 0x12c00, 0x786, 0xc000, 0x787};
const i16 c1p24c[] = {32767, 0, 32704, 16384, 32704, 16384, -128, 16384, -128, 16384, 0, 16384, 0, 0, 0, 16384, 0, 0, 0, 0, 0, 0, 29491, 0, 0, 16384, 0, 6, 0};
const u32 c1p24f[] = {0xc1000};
const CspKind c1p24[] = {{c1p24k0w, c1p24c, c1p24k0}};
// chip 1, words 440 to 534
void c1p25k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[242] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s1 = sat(a1); c.multiplier[0] = s1;
  const i32 v2 = wr(mul(m[125], 16384) >> 14);
  const i32 v4 = wr(mul(m[151], 16384) >> 14);
  const i32 s5 = m[100] = sat(v2); const i32 v5 = wr(mul(s5, (c.multiplier[0] >> 8)) >> 15);
  const i32 v6 = wr(v5 + (mul(m[101], ~(c.multiplier[1] >> 8)) >> 14));
  const i32 v7 = wr(v6 + (mul(m[103], 16384) >> 14));
  const i32 v8 = wr(v7 + (mul(m[105], (c.multiplier[1] >> 8)) >> 14));
  const i32 v9 = wr(v8 + (mul(m[107], ~(c.multiplier[0] >> 8)) >> 15));
  const i32 s10 = m[126] = sat(v4); const i32 v10 = wr(mul(s10, (c.multiplier[0] >> 8)) >> 15);
  const i32 v11 = wr(v10 + (mul(m[127], ~(c.multiplier[1] >> 8)) >> 14));
  const i32 v12 = wr(v11 + (mul(m[129], 16384) >> 14));
  const i32 v13 = wr(v12 + (mul(m[131], (c.multiplier[1] >> 8)) >> 14));
  const i32 v14 = wr(v13 + (mul(m[133], ~(c.multiplier[0] >> 8)) >> 15));
  const i32 s15 = m[104] = sat(v9); const i32 v15 = wr(mul(s15, (c.multiplier[0] >> 8)) >> 15);
  const i32 v16 = wr(v15 + (mul(m[105], ~(c.multiplier[1] >> 8)) >> 14));
  const i32 v17 = wr(v16 + (mul(m[107], 16384) >> 14));
  const i32 v18 = wr(v17 + (mul(m[109], (c.multiplier[1] >> 8)) >> 14));
  const i32 v19 = wr(v18 + (mul(m[111], ~(c.multiplier[0] >> 8)) >> 15));
  const i32 s20 = m[130] = sat(v14); const i32 v20 = wr(mul(s20, (c.multiplier[0] >> 8)) >> 15);
  const i32 v21 = wr(v20 + (mul(m[131], ~(c.multiplier[1] >> 8)) >> 14));
  const i32 v22 = wr(v21 + (mul(m[133], 16384) >> 14));
  const i32 v23 = wr(v22 + (mul(m[135], (c.multiplier[1] >> 8)) >> 14));
  const i32 v24 = wr(v23 + (mul(m[137], ~(c.multiplier[0] >> 8)) >> 15));
  const i32 s25 = m[108] = sat(v19); const i32 v25 = wr(mul(s25, (c.multiplier[0] >> 8)) >> 15);
  const i32 v26 = wr(v25 + (mul(m[109], ~(c.multiplier[1] >> 8)) >> 14));
  const i32 v27 = wr(v26 + (mul(m[111], 16384) >> 14));
  const i32 v28 = wr(v27 + (mul(m[113], (c.multiplier[1] >> 8)) >> 14));
  const i32 v29 = wr(v28 + (mul(m[115], ~(c.multiplier[0] >> 8)) >> 15));
  const i32 s30 = m[134] = sat(v24); const i32 v30 = wr(mul(s30, (c.multiplier[0] >> 8)) >> 15);
  const i32 v31 = wr(v30 + (mul(m[135], ~(c.multiplier[1] >> 8)) >> 14));
  const i32 v32 = wr(v31 + (mul(m[137], 16384) >> 14));
  const i32 v33 = wr(v32 + (mul(m[139], (c.multiplier[1] >> 8)) >> 14));
  const i32 v34 = wr(v33 + (mul(m[141], ~(c.multiplier[0] >> 8)) >> 15));
  const i32 s35 = m[243] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s36 = m[112] = sat(v29); const i32 v36 = wr(mul(s36, (c.multiplier[0] >> 8)) >> 15);
  const i32 v37 = wr(v36 + (mul(m[113], ~(c.multiplier[1] >> 8)) >> 14));
  const i32 v38 = wr(v37 + (mul(m[115], 16384) >> 14));
  const i32 v39 = wr(v38 + (mul(m[117], (c.multiplier[1] >> 8)) >> 14));
  const i32 v40 = wr(v39 + (mul(m[119], ~(c.multiplier[0] >> 8)) >> 15));
  const i32 s41 = m[138] = sat(v34); const i32 v41 = wr(mul(s41, (c.multiplier[0] >> 8)) >> 15);
  const i32 v42 = wr(v41 + (mul(m[139], ~(c.multiplier[1] >> 8)) >> 14));
  const i32 v43 = wr(v42 + (mul(m[141], 16384) >> 14));
  const i32 v44 = wr(v43 + (mul(m[143], (c.multiplier[1] >> 8)) >> 14));
  const i32 v45 = wr(v44 + (mul(m[145], ~(c.multiplier[0] >> 8)) >> 15));
  const i32 s46 = m[116] = sat(v40); const i32 v46 = wr(mul(s46, 16384) >> 14);
  const i32 s48 = m[142] = sat(v45); const i32 v48 = wr(mul(s48, 16384) >> 14);
  const i32 s49 = m[282] = sat(v46);
  const i32 v50 = wr(mul(m[101], 16384) >> 14);
  const i32 v51 = wr(mul(m[105], 16384) >> 14);
  const i32 v52 = wr(mul(m[109], 16384) >> 14);
  const i32 s53 = m[102] = sat(v50);
  const i32 s54 = m[106] = sat(v51);
  const i32 s55 = m[110] = sat(v52);
  const i32 s56 = m[283] = sat(v48);
  const i32 v57 = wr(mul(m[127], 16384) >> 14);
  const i32 v58 = wr(mul(m[131], 16384) >> 14);
  const i32 v59 = wr(mul(m[135], 16384) >> 14);
  const i32 s60 = m[128] = sat(v57);
  const i32 s61 = m[132] = sat(v58);
  const i32 s62 = m[136] = sat(v59);
  const i32 v63 = wr(mul(m[113], 16384) >> 14);
  const i32 v64 = wr(mul(m[117], 16384) >> 14);
  const i32 s65 = m[244] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s66 = m[114] = sat(v63);
  const i32 s67 = m[118] = sat(v64);
  const i32 v68 = wr(mul(m[139], 16384) >> 14);
  const i32 v69 = wr(mul(m[143], 16384) >> 14);
  const i32 s71 = m[140] = sat(v68);
  const i32 s72 = m[144] = sat(v69);
  const i32 v73 = wr(mul(m[282], 32704) >> 15);
  const i32 v74 = wr(v73 + (mul(m[123], 16384) >> 14));
  const i32 v75 = wr(mul(m[283], 32704) >> 15);
  const i32 v76 = wr(v75 + (mul(m[149], 16384) >> 14));
  const i32 s77 = m[282] = sat(v74); const i32 v77 = wr(mul(s77, -128) >> 15);
  const i32 v78 = wr(v77 + (mul(m[123], 16384) >> 14));
  const i32 s79 = m[283] = sat(v76); const i32 v79 = wr(mul(s79, -128) >> 15);
  const i32 v80 = wr(v79 + (mul(m[149], 16384) >> 14));
  const i32 s81 = m[122] = sat(v78);
  const i32 v82 = wr(mul(m[282], c.coefficient[522]) >> 15);
  const i32 v83 = wr(v82 + (mul(m[152], 4096) >> 15));
  const i32 s84 = m[148] = sat(v80);
  const i32 v85 = wr(mul(m[283], c.coefficient[525]) >> 15);
  const i32 v86 = wr(v85 + (mul(m[153], 4096) >> 15));
  const i32 s87 = m[124] = sat(v83);
  const i32 v88 = wr(mul(m[282], 16384) >> 11);
  const i32 s89 = m[150] = sat(v86);
  const i32 v90 = wr(mul(m[283], 16384) >> 11);
  const i32 s91 = m[282] = sat(v88); const i32 v91 = wr(mul(s91, c.coefficient[531]) >> 15);
  const i32 v92 = wr(v91 + (mul(m[152], 32767) >> 15));
  const i32 s93 = m[283] = sat(v90); const i32 v93 = wr(mul(s93, c.coefficient[533]) >> 15);
  const i32 v94 = wr(v93 + (mul(m[153], 32767) >> 15));
  c.hist[0][0] = v92; c.hist[0][1] = v92; c.hist[0][2] = v92; c.hist[1][0] = v94; c.hist[1][1] = v93; c.hist[1][2] = v90;
}
const u32 c1p25k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2f2, 0x40786, 0x1207d, 0, 0x13097, 0xcc64, 0x1e065, 0x10067, 0x1e069, 0xe06b, 0xde7e, 0x1f07f, 0x11081, 0x1f083, 0xf085, 0xcc68, 0x1e069, 0x1006b, 0x1e06d, 0xe06f, 0xde82, 0x1f083, 0x11085, 0x1f087, 0xf089, 0xcc6c, 0x1e06d, 0x1006f, 0x1e071, 0xe073, 0xde86, 0x1f087, 0x11089, 0x1f08b, 0xf08d, 0x2f3, 0xcc70, 0x1e071, 0x10073, 0x1e075, 0xe077, 0xde8a, 0x1f08b, 0x1108d, 0x1f08f, 0x4f091, 0x12c74, 0, 0x13e8e, 0xd1a, 0x12065, 0x12069, 0x1206d, 0xc66, 0xc6a, 0xc6e, 0xf1b, 0x1307f, 0x13083, 0x13087, 0xe80, 0xe84, 0xe88, 0x12071, 0x12075, 0x2f4, 0xc72, 0xc76, 0x5308b, 0x1308f, 0, 0xe8c, 0xe90, 0x211a, 0x1007b, 0x311b, 0x11095, 0x2d1a, 0x1007b, 0x3f1b, 0x11095, 0xc7a, 0x211a, 0x98, 0xe94, 0x311b, 0x1099, 0xc7c, 0x3211a, 0xe96, 0x3311b, 0x2d1a, 0x98, 0x3f1b, 0x1099};
const i16 c1p25c[] = {0, 0, 16384, 0, 16384, 6, 5, 16384, 7, 4, 6, 5, 16384, 7, 4, 6, 5, 16384, 7, 4, 6, 5, 16384, 7, 4, 6, 5, 16384, 7, 4, 6, 5, 16384, 7, 4, 0, 6, 5, 16384, 7, 4, 6, 5, 16384, 7, 4, 16384, 0, 16384, 0, 16384, 16384, 16384, 0, 0, 0, 0, 16384, 16384, 16384, 0, 0, 0, 16384, 16384, 0, 0, 0, 16384, 16384, 0, 0, 0, 32704, 16384, 32704, 16384, -128, 16384, -128, 16384, 0, 0, 4096, 0, 0, 4096, 0, 16384, 0, 16384, 0, 32767, 0, 32767};
const u32 c1p25f[] = {0x0, 0x0, 0x28240000};
const CspKind c1p25[] = {{c1p25k0w, c1p25c, c1p25k0}};
// chip 1, words 535 to 535
void c1p26k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[15] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p26k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc0f};
void c1p26k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[16] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p26k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc10};
void c1p26k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[20] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p26k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc14};
void c1p26k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[28] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p26k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc1c};
void c1p26k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[32] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p26k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc20};
const i16 c1p26c[] = {0};
const u32 c1p26f[] = {0x0};
const CspKind c1p26[] = {{c1p26k0w, c1p26c, c1p26k0}, {c1p26k1w, c1p26c, c1p26k1}, {c1p26k2w, c1p26c, c1p26k2}, {c1p26k3w, c1p26c, c1p26k3}, {c1p26k4w, c1p26c, c1p26k4}};
// chip 1, words 536 to 537
void c1p27k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(0x400000, 32767) >> 14);
  const i32 s1 = m[15] = sat(b1);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p27k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12002, 0xe0f};
void c1p27k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(0x400000, 32767) >> 14);
  const i32 s1 = m[18] = sat(b1);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p27k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12002, 0xe12};
void c1p27k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(0x400000, 32767) >> 14);
  const i32 s1 = m[22] = sat(b1);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p27k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12002, 0xe16};
void c1p27k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(0x400000, 32767) >> 14);
  const i32 s1 = m[30] = sat(b1);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p27k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12002, 0xe1e};
void c1p27k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(0x400000, 32767) >> 14);
  const i32 s1 = m[33] = sat(b1);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p27k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12002, 0xe21};
const i16 c1p27c[] = {32767, 0};
const u32 c1p27f[] = {0x0};
const CspKind c1p27[] = {{c1p27k0w, c1p27c, c1p27k0}, {c1p27k1w, c1p27c, c1p27k1}, {c1p27k2w, c1p27c, c1p27k2}, {c1p27k3w, c1p27c, c1p27k3}, {c1p27k4w, c1p27c, c1p27k4}};
// chip 1, words 538 to 553
void c1p28k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[245] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s1 = m[0] = sat(a1); const i32 v1 = wr(mul(s1, 23) >> 15);
  const i32 v2 = wr(v1 + (mul(m[230], 32745) >> 15));
  const i32 s5 = sat(v2); c.multiplier[0] = s5;
  const i32 v6 = wr(mul(m[29], (c.multiplier[0] >> 8)) >> 15);
  const i32 s7 = m[229] = sat(v2);
  const i32 v8 = wr(mul(m[31], (c.multiplier[0] >> 8)) >> 15);
  const i32 s9 = m[157] = sat(v6);
  const i32 v10 = wr(mul(m[160], c.coefficient[548]) >> 15);
  const i32 v11 = wr(v10 + (mul(m[162], c.coefficient[549]) >> 14));
  const i32 s12 = m[193] = sat(v8);
  const i32 v13 = wr(mul(m[196], c.coefficient[551]) >> 15);
  const i32 v14 = wr(v13 + (mul(m[198], c.coefficient[552]) >> 14));
  const i32 s15 = m[161] = sat(v11); const i32 v15 = wr(mul(s15, 16384) >> 14);
  c.hist[0][0] = v15; c.hist[0][1] = v11; c.hist[0][2] = v11; c.hist[1][0] = v14; c.hist[1][1] = v14; c.hist[1][2] = v13;
}
const u32 c1p28k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2f5, 0x42c00, 0x400e6, 0, 0, 0x786, 0xc01d, 0xce5, 0xd01f, 0xc9d, 0x20a0, 0x100a2, 0xec1, 0x30c4, 0x110c6, 0x12ca1};
const i16 c1p28c[] = {0, 23, 32745, 0, 0, 0, 6, 0, 6, 0, 0, 0, 0, 0, 0, 16384};
const u32 c1p28f[] = {0x6c00};
const CspKind c1p28[] = {{c1p28k0w, c1p28c, c1p28k0}};
// chip 1, words 554 to 560
void c1p29k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[157], c.coefficient[554]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[158], c.coefficient[555]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[160], c.coefficient[556]) >> 15));
  const i32 s3 = m[197] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[193], c.coefficient[558]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[194], c.coefficient[559]) >> 15));
  const i32 v6 = wr(v5 + (mul(m[196], c.coefficient[560]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p29k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x9d, 0x9e, 0xa0, 0x13ec5, 0x10c1, 0x10c2, 0x10c4};
void c1p29k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[157], c.coefficient[554]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[158], c.coefficient[555]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[160], c.coefficient[556]) >> 15));
  const i32 s3 = m[197] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[193], c.coefficient[558]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[194], c.coefficient[559]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[196], c.coefficient[560]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p29k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x1009d, 0x1009e, 0xa0, 0x13ec5, 0x110c1, 0x110c2, 0x10c4};
void c1p29k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[157], c.coefficient[554]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[158], c.coefficient[555]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[160], c.coefficient[556]) >> 14));
  const i32 s3 = m[197] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[193], c.coefficient[558]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[194], c.coefficient[559]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[196], c.coefficient[560]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p29k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x1009d, 0x1009e, 0x100a0, 0x13ec5, 0x110c1, 0x110c2, 0x110c4};
void c1p29k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[157], c.coefficient[554]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[158], c.coefficient[555]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[160], c.coefficient[556]) >> 13));
  const i32 s3 = m[197] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[193], c.coefficient[558]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[194], c.coefficient[559]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[196], c.coefficient[560]) >> 13));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p29k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x1009d, 0x1009e, 0x200a0, 0x13ec5, 0x110c1, 0x110c2, 0x210c4};
void c1p29k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[157], c.coefficient[554]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[158], c.coefficient[555]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[160], c.coefficient[556]) >> 11));
  const i32 s3 = m[197] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[193], c.coefficient[558]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[194], c.coefficient[559]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[196], c.coefficient[560]) >> 11));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p29k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x1009d, 0x1009e, 0x300a0, 0x13ec5, 0x110c1, 0x110c2, 0x310c4};
const i16 c1p29c[] = {0, 0, 0, 16384, 0, 0, 0};
const u32 c1p29f[] = {0x77};
const CspKind c1p29[] = {{c1p29k0w, c1p29c, c1p29k0}, {c1p29k1w, c1p29c, c1p29k1}, {c1p29k2w, c1p29c, c1p29k2}, {c1p29k3w, c1p29c, c1p29k3}, {c1p29k4w, c1p29c, c1p29k4}};
// chip 1, words 561 to 576
void c1p30k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[561]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[160], c.coefficient[562]) >> 14));
  const i32 s2 = m[0] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[563]) >> 14);
  const i32 v3 = wr(v2 + (mul(m[196], c.coefficient[564]) >> 14));
  const i32 s4 = m[159] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[565]) >> 15);
  const i32 v5 = wr(v4 + (mul(m[157], 32767) >> 15));
  const i32 s6 = m[246] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s7 = m[195] = sat(v3); const i32 v7 = wr(mul(s7, c.coefficient[568]) >> 15);
  const i32 v8 = wr(v7 + (mul(m[193], 32767) >> 15));
  const i32 s9 = m[163] = sat(v5);
  const i32 v10 = wr(mul(m[166], c.coefficient[571]) >> 15);
  const i32 v11 = wr(v10 + (mul(m[168], c.coefficient[572]) >> 14));
  const i32 s12 = m[199] = sat(v8);
  const i32 v13 = wr(mul(m[202], c.coefficient[574]) >> 15);
  const i32 v14 = wr(v13 + (mul(m[204], c.coefficient[575]) >> 14));
  const i32 s15 = m[167] = sat(v11); const i32 v15 = wr(mul(s15, 16384) >> 14);
  c.hist[0][0] = v15; c.hist[0][1] = v11; c.hist[0][2] = v11; c.hist[1][0] = v14; c.hist[1][1] = v14; c.hist[1][2] = v13;
}
const u32 c1p30k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c00, 0x100a0, 0x13e00, 0x110c4, 0x2c9f, 0x9d, 0x2f6, 0x3ec3, 0x10c1, 0xca3, 0x20a6, 0x100a8, 0xec7, 0x30ca, 0x110cc, 0x12ca7};
void c1p30k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[561]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[160], c.coefficient[562]) >> 14));
  const i32 s2 = m[0] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[563]) >> 14);
  const i32 v3 = wr(v2 + (mul(m[196], c.coefficient[564]) >> 14));
  const i32 s4 = m[159] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[565]) >> 14);
  const i32 v5 = wr(v4 + (mul(m[157], 32767) >> 15));
  const i32 s6 = m[246] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s7 = m[195] = sat(v3); const i32 v7 = wr(mul(s7, c.coefficient[568]) >> 14);
  const i32 v8 = wr(v7 + (mul(m[193], 32767) >> 15));
  const i32 s9 = m[163] = sat(v5);
  const i32 v10 = wr(mul(m[166], c.coefficient[571]) >> 15);
  const i32 v11 = wr(v10 + (mul(m[168], c.coefficient[572]) >> 14));
  const i32 s12 = m[199] = sat(v8);
  const i32 v13 = wr(mul(m[202], c.coefficient[574]) >> 15);
  const i32 v14 = wr(v13 + (mul(m[204], c.coefficient[575]) >> 14));
  const i32 s15 = m[167] = sat(v11); const i32 v15 = wr(mul(s15, 16384) >> 14);
  c.hist[0][0] = v15; c.hist[0][1] = v11; c.hist[0][2] = v11; c.hist[1][0] = v14; c.hist[1][1] = v14; c.hist[1][2] = v13;
}
const u32 c1p30k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c00, 0x100a0, 0x13e00, 0x110c4, 0x12c9f, 0x9d, 0x2f6, 0x13ec3, 0x10c1, 0xca3, 0x20a6, 0x100a8, 0xec7, 0x30ca, 0x110cc, 0x12ca7};
void c1p30k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[561]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[160], c.coefficient[562]) >> 14));
  const i32 s2 = m[0] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[563]) >> 14);
  const i32 v3 = wr(v2 + (mul(m[196], c.coefficient[564]) >> 14));
  const i32 s4 = m[159] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[565]) >> 13);
  const i32 v5 = wr(v4 + (mul(m[157], 32767) >> 15));
  const i32 s6 = m[246] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s7 = m[195] = sat(v3); const i32 v7 = wr(mul(s7, c.coefficient[568]) >> 13);
  const i32 v8 = wr(v7 + (mul(m[193], 32767) >> 15));
  const i32 s9 = m[163] = sat(v5);
  const i32 v10 = wr(mul(m[166], c.coefficient[571]) >> 15);
  const i32 v11 = wr(v10 + (mul(m[168], c.coefficient[572]) >> 14));
  const i32 s12 = m[199] = sat(v8);
  const i32 v13 = wr(mul(m[202], c.coefficient[574]) >> 15);
  const i32 v14 = wr(v13 + (mul(m[204], c.coefficient[575]) >> 14));
  const i32 s15 = m[167] = sat(v11); const i32 v15 = wr(mul(s15, 16384) >> 14);
  c.hist[0][0] = v15; c.hist[0][1] = v11; c.hist[0][2] = v11; c.hist[1][0] = v14; c.hist[1][1] = v14; c.hist[1][2] = v13;
}
const u32 c1p30k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c00, 0x100a0, 0x13e00, 0x110c4, 0x22c9f, 0x9d, 0x2f6, 0x23ec3, 0x10c1, 0xca3, 0x20a6, 0x100a8, 0xec7, 0x30ca, 0x110cc, 0x12ca7};
const i16 c1p30c[] = {0, 0, 0, 0, 0, 32767, 0, 0, 32767, 0, 0, 0, 0, 0, 0, 16384};
const u32 c1p30f[] = {0x6c9f};
const CspKind c1p30[] = {{c1p30k0w, c1p30c, c1p30k0}, {c1p30k1w, c1p30c, c1p30k1}, {c1p30k2w, c1p30c, c1p30k2}};
// chip 1, words 577 to 583
void c1p31k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[163], c.coefficient[577]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[164], c.coefficient[578]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[166], c.coefficient[579]) >> 15));
  const i32 s3 = m[203] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[199], c.coefficient[581]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[200], c.coefficient[582]) >> 15));
  const i32 v6 = wr(v5 + (mul(m[202], c.coefficient[583]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p31k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xa3, 0xa4, 0xa6, 0x13ecb, 0x10c7, 0x10c8, 0x10ca};
void c1p31k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[163], c.coefficient[577]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[164], c.coefficient[578]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[166], c.coefficient[579]) >> 15));
  const i32 s3 = m[203] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[199], c.coefficient[581]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[200], c.coefficient[582]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[202], c.coefficient[583]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p31k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x100a3, 0x100a4, 0xa6, 0x13ecb, 0x110c7, 0x110c8, 0x10ca};
void c1p31k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[163], c.coefficient[577]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[164], c.coefficient[578]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[166], c.coefficient[579]) >> 14));
  const i32 s3 = m[203] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[199], c.coefficient[581]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[200], c.coefficient[582]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[202], c.coefficient[583]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p31k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x100a3, 0x100a4, 0x100a6, 0x13ecb, 0x110c7, 0x110c8, 0x110ca};
void c1p31k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[163], c.coefficient[577]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[164], c.coefficient[578]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[166], c.coefficient[579]) >> 13));
  const i32 s3 = m[203] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[199], c.coefficient[581]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[200], c.coefficient[582]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[202], c.coefficient[583]) >> 13));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p31k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x100a3, 0x100a4, 0x200a6, 0x13ecb, 0x110c7, 0x110c8, 0x210ca};
void c1p31k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[163], c.coefficient[577]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[164], c.coefficient[578]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[166], c.coefficient[579]) >> 11));
  const i32 s3 = m[203] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[199], c.coefficient[581]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[200], c.coefficient[582]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[202], c.coefficient[583]) >> 11));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p31k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x100a3, 0x100a4, 0x300a6, 0x13ecb, 0x110c7, 0x110c8, 0x310ca};
const i16 c1p31c[] = {0, 0, 0, 16384, 0, 0, 0};
const u32 c1p31f[] = {0x77};
const CspKind c1p31[] = {{c1p31k0w, c1p31c, c1p31k0}, {c1p31k1w, c1p31c, c1p31k1}, {c1p31k2w, c1p31c, c1p31k2}, {c1p31k3w, c1p31c, c1p31k3}, {c1p31k4w, c1p31c, c1p31k4}};
// chip 1, words 584 to 599
void c1p32k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[584]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[166], c.coefficient[585]) >> 14));
  const i32 s2 = m[0] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[586]) >> 14);
  const i32 v3 = wr(v2 + (mul(m[202], c.coefficient[587]) >> 14));
  const i32 s4 = m[165] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[588]) >> 15);
  const i32 v5 = wr(v4 + (mul(m[163], 32767) >> 15));
  const i32 s6 = m[201] = sat(v3); const i32 v6 = wr(mul(s6, c.coefficient[590]) >> 15);
  const i32 v7 = wr(v6 + (mul(m[199], 32767) >> 15));
  const i32 s8 = m[169] = sat(v5);
  const i32 v9 = wr(mul(m[172], c.coefficient[593]) >> 15);
  const i32 v10 = wr(v9 + (mul(m[174], c.coefficient[594]) >> 14));
  const i32 s11 = m[205] = sat(v7);
  const i32 v12 = wr(mul(m[208], c.coefficient[596]) >> 15);
  const i32 v13 = wr(v12 + (mul(m[210], c.coefficient[597]) >> 14));
  const i32 s14 = m[247] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s15 = m[173] = sat(v10); const i32 v15 = wr(mul(s15, 16384) >> 14);
  c.hist[0][0] = v15; c.hist[0][1] = v10; c.hist[0][2] = v10; c.hist[1][0] = v13; c.hist[1][1] = v13; c.hist[1][2] = v13;
}
const u32 c1p32k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c00, 0x100a6, 0x13e00, 0x110ca, 0x2ca5, 0xa3, 0x3ec9, 0x10c7, 0xca9, 0x20ac, 0x100ae, 0xecd, 0x30d0, 0x110d2, 0x2f7, 0x12cad};
void c1p32k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[584]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[166], c.coefficient[585]) >> 14));
  const i32 s2 = m[0] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[586]) >> 14);
  const i32 v3 = wr(v2 + (mul(m[202], c.coefficient[587]) >> 14));
  const i32 s4 = m[165] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[588]) >> 14);
  const i32 v5 = wr(v4 + (mul(m[163], 32767) >> 15));
  const i32 s6 = m[201] = sat(v3); const i32 v6 = wr(mul(s6, c.coefficient[590]) >> 14);
  const i32 v7 = wr(v6 + (mul(m[199], 32767) >> 15));
  const i32 s8 = m[169] = sat(v5);
  const i32 v9 = wr(mul(m[172], c.coefficient[593]) >> 15);
  const i32 v10 = wr(v9 + (mul(m[174], c.coefficient[594]) >> 14));
  const i32 s11 = m[205] = sat(v7);
  const i32 v12 = wr(mul(m[208], c.coefficient[596]) >> 15);
  const i32 v13 = wr(v12 + (mul(m[210], c.coefficient[597]) >> 14));
  const i32 s14 = m[247] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s15 = m[173] = sat(v10); const i32 v15 = wr(mul(s15, 16384) >> 14);
  c.hist[0][0] = v15; c.hist[0][1] = v10; c.hist[0][2] = v10; c.hist[1][0] = v13; c.hist[1][1] = v13; c.hist[1][2] = v13;
}
const u32 c1p32k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c00, 0x100a6, 0x13e00, 0x110ca, 0x12ca5, 0xa3, 0x13ec9, 0x10c7, 0xca9, 0x20ac, 0x100ae, 0xecd, 0x30d0, 0x110d2, 0x2f7, 0x12cad};
void c1p32k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[584]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[166], c.coefficient[585]) >> 14));
  const i32 s2 = m[0] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[586]) >> 14);
  const i32 v3 = wr(v2 + (mul(m[202], c.coefficient[587]) >> 14));
  const i32 s4 = m[165] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[588]) >> 13);
  const i32 v5 = wr(v4 + (mul(m[163], 32767) >> 15));
  const i32 s6 = m[201] = sat(v3); const i32 v6 = wr(mul(s6, c.coefficient[590]) >> 13);
  const i32 v7 = wr(v6 + (mul(m[199], 32767) >> 15));
  const i32 s8 = m[169] = sat(v5);
  const i32 v9 = wr(mul(m[172], c.coefficient[593]) >> 15);
  const i32 v10 = wr(v9 + (mul(m[174], c.coefficient[594]) >> 14));
  const i32 s11 = m[205] = sat(v7);
  const i32 v12 = wr(mul(m[208], c.coefficient[596]) >> 15);
  const i32 v13 = wr(v12 + (mul(m[210], c.coefficient[597]) >> 14));
  const i32 s14 = m[247] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s15 = m[173] = sat(v10); const i32 v15 = wr(mul(s15, 16384) >> 14);
  c.hist[0][0] = v15; c.hist[0][1] = v10; c.hist[0][2] = v10; c.hist[1][0] = v13; c.hist[1][1] = v13; c.hist[1][2] = v13;
}
const u32 c1p32k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c00, 0x100a6, 0x13e00, 0x110ca, 0x22ca5, 0xa3, 0x23ec9, 0x10c7, 0xca9, 0x20ac, 0x100ae, 0xecd, 0x30d0, 0x110d2, 0x2f7, 0x12cad};
const i16 c1p32c[] = {0, 0, 0, 0, 0, 32767, 0, 32767, 0, 0, 0, 0, 0, 0, 0, 16384};
const u32 c1p32f[] = {0x365f};
const CspKind c1p32[] = {{c1p32k0w, c1p32c, c1p32k0}, {c1p32k1w, c1p32c, c1p32k1}, {c1p32k2w, c1p32c, c1p32k2}};
// chip 1, words 600 to 606
void c1p33k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[169], c.coefficient[600]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[170], c.coefficient[601]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[172], c.coefficient[602]) >> 15));
  const i32 s3 = m[209] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[205], c.coefficient[604]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[206], c.coefficient[605]) >> 15));
  const i32 v6 = wr(v5 + (mul(m[208], c.coefficient[606]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p33k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xa9, 0xaa, 0xac, 0x13ed1, 0x10cd, 0x10ce, 0x10d0};
void c1p33k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[169], c.coefficient[600]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[170], c.coefficient[601]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[172], c.coefficient[602]) >> 11));
  const i32 s3 = m[209] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[205], c.coefficient[604]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[206], c.coefficient[605]) >> 15));
  const i32 v6 = wr(v5 + (mul(m[208], c.coefficient[606]) >> 11));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p33k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xa9, 0xaa, 0x300ac, 0x13ed1, 0x10cd, 0x10ce, 0x310d0};
void c1p33k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[169], c.coefficient[600]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[170], c.coefficient[601]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[172], c.coefficient[602]) >> 15));
  const i32 s3 = m[209] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[205], c.coefficient[604]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[206], c.coefficient[605]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[208], c.coefficient[606]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p33k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x100a9, 0x100aa, 0xac, 0x13ed1, 0x110cd, 0x110ce, 0x10d0};
void c1p33k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[169], c.coefficient[600]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[170], c.coefficient[601]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[172], c.coefficient[602]) >> 14));
  const i32 s3 = m[209] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[205], c.coefficient[604]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[206], c.coefficient[605]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[208], c.coefficient[606]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p33k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x100a9, 0x100aa, 0x100ac, 0x13ed1, 0x110cd, 0x110ce, 0x110d0};
void c1p33k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[169], c.coefficient[600]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[170], c.coefficient[601]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[172], c.coefficient[602]) >> 13));
  const i32 s3 = m[209] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[205], c.coefficient[604]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[206], c.coefficient[605]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[208], c.coefficient[606]) >> 13));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p33k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x100a9, 0x100aa, 0x200ac, 0x13ed1, 0x110cd, 0x110ce, 0x210d0};
void c1p33k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[169], c.coefficient[600]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[170], c.coefficient[601]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[172], c.coefficient[602]) >> 11));
  const i32 s3 = m[209] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[205], c.coefficient[604]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[206], c.coefficient[605]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[208], c.coefficient[606]) >> 11));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p33k5w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x100a9, 0x100aa, 0x300ac, 0x13ed1, 0x110cd, 0x110ce, 0x310d0};
const i16 c1p33c[] = {0, 0, 0, 16384, 0, 0, 0};
const u32 c1p33f[] = {0x77};
const CspKind c1p33[] = {{c1p33k0w, c1p33c, c1p33k0}, {c1p33k1w, c1p33c, c1p33k1}, {c1p33k2w, c1p33c, c1p33k2}, {c1p33k3w, c1p33c, c1p33k3}, {c1p33k4w, c1p33c, c1p33k4}, {c1p33k5w, c1p33c, c1p33k5}};
// chip 1, words 607 to 621
void c1p34k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[607]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[172], c.coefficient[608]) >> 14));
  const i32 s2 = m[0] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[609]) >> 14);
  const i32 v3 = wr(v2 + (mul(m[208], c.coefficient[610]) >> 14));
  const i32 s4 = m[171] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[611]) >> 15);
  const i32 v5 = wr(v4 + (mul(m[169], 32767) >> 15));
  const i32 s6 = m[207] = sat(v3); const i32 v6 = wr(mul(s6, c.coefficient[613]) >> 15);
  const i32 v7 = wr(v6 + (mul(m[205], 32767) >> 15));
  const i32 s8 = m[175] = sat(v5);
  const i32 v9 = wr(mul(m[178], c.coefficient[616]) >> 15);
  const i32 v10 = wr(v9 + (mul(m[180], c.coefficient[617]) >> 14));
  const i32 s11 = m[211] = sat(v7);
  const i32 v12 = wr(mul(m[214], c.coefficient[619]) >> 15);
  const i32 v13 = wr(v12 + (mul(m[216], c.coefficient[620]) >> 14));
  const i32 s14 = m[179] = sat(v10); const i32 v14 = wr(mul(s14, 16384) >> 14);
  c.hist[0][0] = v14; c.hist[0][1] = v10; c.hist[0][2] = v10; c.hist[1][0] = v13; c.hist[1][1] = v13; c.hist[1][2] = v12;
}
const u32 c1p34k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c00, 0x100ac, 0x13e00, 0x110d0, 0x2cab, 0xa9, 0x3ecf, 0x10cd, 0xcaf, 0x20b2, 0x100b4, 0xed3, 0x30d6, 0x110d8, 0x12cb3};
void c1p34k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[607]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[172], c.coefficient[608]) >> 14));
  const i32 s2 = m[0] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[609]) >> 14);
  const i32 v3 = wr(v2 + (mul(m[208], c.coefficient[610]) >> 14));
  const i32 s4 = m[171] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[611]) >> 14);
  const i32 v5 = wr(v4 + (mul(m[169], 32767) >> 15));
  const i32 s6 = m[207] = sat(v3); const i32 v6 = wr(mul(s6, c.coefficient[613]) >> 14);
  const i32 v7 = wr(v6 + (mul(m[205], 32767) >> 15));
  const i32 s8 = m[175] = sat(v5);
  const i32 v9 = wr(mul(m[178], c.coefficient[616]) >> 15);
  const i32 v10 = wr(v9 + (mul(m[180], c.coefficient[617]) >> 14));
  const i32 s11 = m[211] = sat(v7);
  const i32 v12 = wr(mul(m[214], c.coefficient[619]) >> 15);
  const i32 v13 = wr(v12 + (mul(m[216], c.coefficient[620]) >> 14));
  const i32 s14 = m[179] = sat(v10); const i32 v14 = wr(mul(s14, 16384) >> 14);
  c.hist[0][0] = v14; c.hist[0][1] = v10; c.hist[0][2] = v10; c.hist[1][0] = v13; c.hist[1][1] = v13; c.hist[1][2] = v12;
}
const u32 c1p34k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c00, 0x100ac, 0x13e00, 0x110d0, 0x12cab, 0xa9, 0x13ecf, 0x10cd, 0xcaf, 0x20b2, 0x100b4, 0xed3, 0x30d6, 0x110d8, 0x12cb3};
void c1p34k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[607]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[172], c.coefficient[608]) >> 14));
  const i32 s2 = m[0] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[609]) >> 14);
  const i32 v3 = wr(v2 + (mul(m[208], c.coefficient[610]) >> 14));
  const i32 s4 = m[171] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[611]) >> 13);
  const i32 v5 = wr(v4 + (mul(m[169], 32767) >> 15));
  const i32 s6 = m[207] = sat(v3); const i32 v6 = wr(mul(s6, c.coefficient[613]) >> 13);
  const i32 v7 = wr(v6 + (mul(m[205], 32767) >> 15));
  const i32 s8 = m[175] = sat(v5);
  const i32 v9 = wr(mul(m[178], c.coefficient[616]) >> 15);
  const i32 v10 = wr(v9 + (mul(m[180], c.coefficient[617]) >> 14));
  const i32 s11 = m[211] = sat(v7);
  const i32 v12 = wr(mul(m[214], c.coefficient[619]) >> 15);
  const i32 v13 = wr(v12 + (mul(m[216], c.coefficient[620]) >> 14));
  const i32 s14 = m[179] = sat(v10); const i32 v14 = wr(mul(s14, 16384) >> 14);
  c.hist[0][0] = v14; c.hist[0][1] = v10; c.hist[0][2] = v10; c.hist[1][0] = v13; c.hist[1][1] = v13; c.hist[1][2] = v12;
}
const u32 c1p34k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c00, 0x100ac, 0x13e00, 0x110d0, 0x22cab, 0xa9, 0x23ecf, 0x10cd, 0xcaf, 0x20b2, 0x100b4, 0xed3, 0x30d6, 0x110d8, 0x12cb3};
const i16 c1p34c[] = {0, 0, 0, 0, 0, 32767, 0, 32767, 0, 0, 0, 0, 0, 0, 16384};
const u32 c1p34f[] = {0x365f};
const CspKind c1p34[] = {{c1p34k0w, c1p34c, c1p34k0}, {c1p34k1w, c1p34c, c1p34k1}, {c1p34k2w, c1p34c, c1p34k2}};
// chip 1, words 622 to 628
void c1p35k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[175], c.coefficient[622]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[176], c.coefficient[623]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[178], c.coefficient[624]) >> 15));
  const i32 s3 = m[215] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[211], c.coefficient[626]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[212], c.coefficient[627]) >> 15));
  const i32 v6 = wr(v5 + (mul(m[214], c.coefficient[628]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p35k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xaf, 0xb0, 0xb2, 0x13ed7, 0x10d3, 0x10d4, 0x10d6};
void c1p35k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[175], c.coefficient[622]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[176], c.coefficient[623]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[178], c.coefficient[624]) >> 13));
  const i32 s3 = m[215] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[211], c.coefficient[626]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[212], c.coefficient[627]) >> 15));
  const i32 v6 = wr(v5 + (mul(m[214], c.coefficient[628]) >> 13));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p35k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xaf, 0xb0, 0x200b2, 0x13ed7, 0x10d3, 0x10d4, 0x210d6};
void c1p35k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[175], c.coefficient[622]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[176], c.coefficient[623]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[178], c.coefficient[624]) >> 11));
  const i32 s3 = m[215] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[211], c.coefficient[626]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[212], c.coefficient[627]) >> 15));
  const i32 v6 = wr(v5 + (mul(m[214], c.coefficient[628]) >> 11));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p35k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xaf, 0xb0, 0x300b2, 0x13ed7, 0x10d3, 0x10d4, 0x310d6};
void c1p35k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[175], c.coefficient[622]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[176], c.coefficient[623]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[178], c.coefficient[624]) >> 15));
  const i32 s3 = m[215] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[211], c.coefficient[626]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[212], c.coefficient[627]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[214], c.coefficient[628]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p35k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x100af, 0x100b0, 0xb2, 0x13ed7, 0x110d3, 0x110d4, 0x10d6};
void c1p35k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[175], c.coefficient[622]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[176], c.coefficient[623]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[178], c.coefficient[624]) >> 14));
  const i32 s3 = m[215] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[211], c.coefficient[626]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[212], c.coefficient[627]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[214], c.coefficient[628]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p35k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x100af, 0x100b0, 0x100b2, 0x13ed7, 0x110d3, 0x110d4, 0x110d6};
void c1p35k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[175], c.coefficient[622]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[176], c.coefficient[623]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[178], c.coefficient[624]) >> 13));
  const i32 s3 = m[215] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[211], c.coefficient[626]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[212], c.coefficient[627]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[214], c.coefficient[628]) >> 13));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p35k5w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x100af, 0x100b0, 0x200b2, 0x13ed7, 0x110d3, 0x110d4, 0x210d6};
const i16 c1p35c[] = {0, 0, 0, 16384, 0, 0, 0};
const u32 c1p35f[] = {0x77};
const CspKind c1p35[] = {{c1p35k0w, c1p35c, c1p35k0}, {c1p35k1w, c1p35c, c1p35k1}, {c1p35k2w, c1p35c, c1p35k2}, {c1p35k3w, c1p35c, c1p35k3}, {c1p35k4w, c1p35c, c1p35k4}, {c1p35k5w, c1p35c, c1p35k5}};
// chip 1, words 629 to 644
void c1p36k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[248] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s1 = m[0] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[630]) >> 14);
  const i32 v2 = wr(v1 + (mul(m[178], c.coefficient[631]) >> 14));
  const i32 s3 = m[0] = sat(b0); const i32 v3 = wr(mul(s3, c.coefficient[632]) >> 14);
  const i32 v4 = wr(v3 + (mul(m[214], c.coefficient[633]) >> 14));
  const i32 s5 = m[177] = sat(v2); const i32 v5 = wr(mul(s5, c.coefficient[634]) >> 15);
  const i32 v6 = wr(v5 + (mul(m[175], 32767) >> 15));
  const i32 s7 = m[213] = sat(v4); const i32 v7 = wr(mul(s7, c.coefficient[636]) >> 15);
  const i32 v8 = wr(v7 + (mul(m[211], 32767) >> 15));
  const i32 s9 = m[181] = sat(v6);
  const i32 v10 = wr(mul(m[184], c.coefficient[639]) >> 15);
  const i32 v11 = wr(v10 + (mul(m[186], c.coefficient[640]) >> 14));
  const i32 s12 = m[217] = sat(v8);
  const i32 v13 = wr(mul(m[220], c.coefficient[642]) >> 15);
  const i32 v14 = wr(v13 + (mul(m[222], c.coefficient[643]) >> 14));
  const i32 s15 = m[185] = sat(v11); const i32 v15 = wr(mul(s15, 16384) >> 14);
  c.hist[0][0] = v15; c.hist[0][1] = v11; c.hist[0][2] = v11; c.hist[1][0] = v14; c.hist[1][1] = v14; c.hist[1][2] = v13;
}
const u32 c1p36k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2f8, 0x12c00, 0x100b2, 0x13e00, 0x110d6, 0x2cb1, 0xaf, 0x3ed5, 0x10d3, 0xcb5, 0x20b8, 0x100ba, 0xed9, 0x30dc, 0x110de, 0x12cb9};
void c1p36k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[248] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s1 = m[0] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[630]) >> 14);
  const i32 v2 = wr(v1 + (mul(m[178], c.coefficient[631]) >> 14));
  const i32 s3 = m[0] = sat(b0); const i32 v3 = wr(mul(s3, c.coefficient[632]) >> 14);
  const i32 v4 = wr(v3 + (mul(m[214], c.coefficient[633]) >> 14));
  const i32 s5 = m[177] = sat(v2); const i32 v5 = wr(mul(s5, c.coefficient[634]) >> 14);
  const i32 v6 = wr(v5 + (mul(m[175], 32767) >> 15));
  const i32 s7 = m[213] = sat(v4); const i32 v7 = wr(mul(s7, c.coefficient[636]) >> 14);
  const i32 v8 = wr(v7 + (mul(m[211], 32767) >> 15));
  const i32 s9 = m[181] = sat(v6);
  const i32 v10 = wr(mul(m[184], c.coefficient[639]) >> 15);
  const i32 v11 = wr(v10 + (mul(m[186], c.coefficient[640]) >> 14));
  const i32 s12 = m[217] = sat(v8);
  const i32 v13 = wr(mul(m[220], c.coefficient[642]) >> 15);
  const i32 v14 = wr(v13 + (mul(m[222], c.coefficient[643]) >> 14));
  const i32 s15 = m[185] = sat(v11); const i32 v15 = wr(mul(s15, 16384) >> 14);
  c.hist[0][0] = v15; c.hist[0][1] = v11; c.hist[0][2] = v11; c.hist[1][0] = v14; c.hist[1][1] = v14; c.hist[1][2] = v13;
}
const u32 c1p36k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2f8, 0x12c00, 0x100b2, 0x13e00, 0x110d6, 0x12cb1, 0xaf, 0x13ed5, 0x10d3, 0xcb5, 0x20b8, 0x100ba, 0xed9, 0x30dc, 0x110de, 0x12cb9};
void c1p36k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[248] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s1 = m[0] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[630]) >> 14);
  const i32 v2 = wr(v1 + (mul(m[178], c.coefficient[631]) >> 14));
  const i32 s3 = m[0] = sat(b0); const i32 v3 = wr(mul(s3, c.coefficient[632]) >> 14);
  const i32 v4 = wr(v3 + (mul(m[214], c.coefficient[633]) >> 14));
  const i32 s5 = m[177] = sat(v2); const i32 v5 = wr(mul(s5, c.coefficient[634]) >> 13);
  const i32 v6 = wr(v5 + (mul(m[175], 32767) >> 15));
  const i32 s7 = m[213] = sat(v4); const i32 v7 = wr(mul(s7, c.coefficient[636]) >> 13);
  const i32 v8 = wr(v7 + (mul(m[211], 32767) >> 15));
  const i32 s9 = m[181] = sat(v6);
  const i32 v10 = wr(mul(m[184], c.coefficient[639]) >> 15);
  const i32 v11 = wr(v10 + (mul(m[186], c.coefficient[640]) >> 14));
  const i32 s12 = m[217] = sat(v8);
  const i32 v13 = wr(mul(m[220], c.coefficient[642]) >> 15);
  const i32 v14 = wr(v13 + (mul(m[222], c.coefficient[643]) >> 14));
  const i32 s15 = m[185] = sat(v11); const i32 v15 = wr(mul(s15, 16384) >> 14);
  c.hist[0][0] = v15; c.hist[0][1] = v11; c.hist[0][2] = v11; c.hist[1][0] = v14; c.hist[1][1] = v14; c.hist[1][2] = v13;
}
const u32 c1p36k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2f8, 0x12c00, 0x100b2, 0x13e00, 0x110d6, 0x22cb1, 0xaf, 0x23ed5, 0x10d3, 0xcb5, 0x20b8, 0x100ba, 0xed9, 0x30dc, 0x110de, 0x12cb9};
const i16 c1p36c[] = {0, 0, 0, 0, 0, 0, 32767, 0, 32767, 0, 0, 0, 0, 0, 0, 16384};
const u32 c1p36f[] = {0x6cbe};
const CspKind c1p36[] = {{c1p36k0w, c1p36c, c1p36k0}, {c1p36k1w, c1p36c, c1p36k1}, {c1p36k2w, c1p36c, c1p36k2}};
// chip 1, words 645 to 651
void c1p37k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[181], c.coefficient[645]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[182], c.coefficient[646]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[184], c.coefficient[647]) >> 15));
  const i32 s3 = m[221] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[217], c.coefficient[649]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[218], c.coefficient[650]) >> 15));
  const i32 v6 = wr(v5 + (mul(m[220], c.coefficient[651]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p37k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xb5, 0xb6, 0xb8, 0x13edd, 0x10d9, 0x10da, 0x10dc};
void c1p37k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[181], c.coefficient[645]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[182], c.coefficient[646]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[184], c.coefficient[647]) >> 14));
  const i32 s3 = m[221] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[217], c.coefficient[649]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[218], c.coefficient[650]) >> 15));
  const i32 v6 = wr(v5 + (mul(m[220], c.coefficient[651]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p37k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xb5, 0xb6, 0x100b8, 0x13edd, 0x10d9, 0x10da, 0x110dc};
void c1p37k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[181], c.coefficient[645]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[182], c.coefficient[646]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[184], c.coefficient[647]) >> 13));
  const i32 s3 = m[221] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[217], c.coefficient[649]) >> 15));
  const i32 v5 = wr(v4 + (mul(m[218], c.coefficient[650]) >> 15));
  const i32 v6 = wr(v5 + (mul(m[220], c.coefficient[651]) >> 13));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p37k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xb5, 0xb6, 0x200b8, 0x13edd, 0x10d9, 0x10da, 0x210dc};
void c1p37k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[181], c.coefficient[645]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[182], c.coefficient[646]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[184], c.coefficient[647]) >> 15));
  const i32 s3 = m[221] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[217], c.coefficient[649]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[218], c.coefficient[650]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[220], c.coefficient[651]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p37k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x100b5, 0x100b6, 0xb8, 0x13edd, 0x110d9, 0x110da, 0x10dc};
void c1p37k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[181], c.coefficient[645]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[182], c.coefficient[646]) >> 14));
  const i32 v2 = wr(v1 + (mul(m[184], c.coefficient[647]) >> 14));
  const i32 s3 = m[221] = sat(b0); const i32 v3 = wr(mul(s3, 16384) >> 14);
  const i32 v4 = wr(v3 + (mul(m[217], c.coefficient[649]) >> 14));
  const i32 v5 = wr(v4 + (mul(m[218], c.coefficient[650]) >> 14));
  const i32 v6 = wr(v5 + (mul(m[220], c.coefficient[651]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v6; c.hist[1][1] = v5; c.hist[1][2] = v4;
}
const u32 c1p37k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x100b5, 0x100b6, 0x100b8, 0x13edd, 0x110d9, 0x110da, 0x110dc};
const i16 c1p37c[] = {0, 0, 0, 16384, 0, 0, 0};
const u32 c1p37f[] = {0x77};
const CspKind c1p37[] = {{c1p37k0w, c1p37c, c1p37k0}, {c1p37k1w, c1p37c, c1p37k1}, {c1p37k2w, c1p37c, c1p37k2}, {c1p37k3w, c1p37c, c1p37k3}, {c1p37k4w, c1p37c, c1p37k4}};
// chip 1, words 652 to 659
void c1p38k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(a2); const i32 v0 = wr(mul(s0, 9211) >> 14);
  const i32 v1 = wr(v0 + (mul(m[184], c.coefficient[653]) >> 14));
  const i32 s2 = m[0] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[654]) >> 14);
  const i32 v3 = wr(v2 + (mul(m[220], c.coefficient[655]) >> 14));
  const i32 s4 = m[183] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[656]) >> 15);
  const i32 v5 = wr(v4 + (mul(m[181], 32767) >> 15));
  const i32 s6 = m[219] = sat(v3); const i32 v6 = wr(mul(s6, c.coefficient[658]) >> 15);
  const i32 v7 = wr(v6 + (mul(m[217], 32767) >> 15));
  c.hist[0][0] = v5; c.hist[0][1] = v5; c.hist[0][2] = v5; c.hist[1][0] = v7; c.hist[1][1] = v6; c.hist[1][2] = v3;
}
const u32 c1p38k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c00, 0x100b8, 0x13e00, 0x110dc, 0x2cb7, 0xb5, 0x3edb, 0x10d9};
void c1p38k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(a2); const i32 v0 = wr(mul(s0, 9211) >> 14);
  const i32 v1 = wr(v0 + (mul(m[184], c.coefficient[653]) >> 14));
  const i32 s2 = m[0] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[654]) >> 14);
  const i32 v3 = wr(v2 + (mul(m[220], c.coefficient[655]) >> 14));
  const i32 s4 = m[183] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[656]) >> 14);
  const i32 v5 = wr(v4 + (mul(m[181], 32767) >> 15));
  const i32 s6 = m[219] = sat(v3); const i32 v6 = wr(mul(s6, c.coefficient[658]) >> 14);
  const i32 v7 = wr(v6 + (mul(m[217], 32767) >> 15));
  c.hist[0][0] = v5; c.hist[0][1] = v5; c.hist[0][2] = v5; c.hist[1][0] = v7; c.hist[1][1] = v6; c.hist[1][2] = v3;
}
const u32 c1p38k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c00, 0x100b8, 0x13e00, 0x110dc, 0x12cb7, 0xb5, 0x13edb, 0x10d9};
void c1p38k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[0] = sat(a2); const i32 v0 = wr(mul(s0, 9211) >> 14);
  const i32 v1 = wr(v0 + (mul(m[184], c.coefficient[653]) >> 14));
  const i32 s2 = m[0] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[654]) >> 14);
  const i32 v3 = wr(v2 + (mul(m[220], c.coefficient[655]) >> 14));
  const i32 s4 = m[183] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[656]) >> 13);
  const i32 v5 = wr(v4 + (mul(m[181], 32767) >> 15));
  const i32 s6 = m[219] = sat(v3); const i32 v6 = wr(mul(s6, c.coefficient[658]) >> 13);
  const i32 v7 = wr(v6 + (mul(m[217], 32767) >> 15));
  c.hist[0][0] = v5; c.hist[0][1] = v5; c.hist[0][2] = v5; c.hist[1][0] = v7; c.hist[1][1] = v6; c.hist[1][2] = v3;
}
const u32 c1p38k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c00, 0x100b8, 0x13e00, 0x110dc, 0x22cb7, 0xb5, 0x23edb, 0x10d9};
const i16 c1p38c[] = {9211, 0, 0, 0, 0, 32767, 0, 32767};
const u32 c1p38f[] = {0x5e};
const CspKind c1p38[] = {{c1p38k0w, c1p38c, c1p38k0}, {c1p38k1w, c1p38c, c1p38k1}, {c1p38k2w, c1p38c, c1p38k2}};
// chip 1, words 660 to 678
void c1p39k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[187] = sat(a2);
  const i32 v1 = wr(mul(m[190], c.coefficient[661]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[192], c.coefficient[662]) >> 14));
  const i32 s3 = m[223] = sat(b0);
  const i32 v4 = wr(mul(m[226], c.coefficient[664]) >> 15);
  const i32 v5 = wr(v4 + (mul(m[228], c.coefficient[665]) >> 14));
  const i32 s6 = m[249] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s7 = m[191] = sat(v2); const i32 v7 = wr(mul(s7, 16384) >> 14);
  const i32 v8 = wr(v7 + (mul(m[187], c.coefficient[668]) >> 15));
  const i32 v9 = wr(v8 + (mul(m[188], c.coefficient[669]) >> 15));
  const i32 v10 = wr(v9 + (mul(m[190], c.coefficient[670]) >> 15));
  const i32 s11 = m[227] = sat(v5); const i32 v11 = wr(mul(s11, 16384) >> 14);
  const i32 v12 = wr(v11 + (mul(m[223], c.coefficient[672]) >> 15));
  const i32 v13 = wr(v12 + (mul(m[224], c.coefficient[673]) >> 15));
  const i32 v14 = wr(v13 + (mul(m[226], c.coefficient[674]) >> 15));
  const i32 s15 = m[0] = sat(v10); const i32 v15 = wr(mul(s15, 17680) >> 14);
  const i32 v16 = wr(v15 + (mul(m[190], c.coefficient[676]) >> 14));
  const i32 s17 = m[0] = sat(v14); const i32 v17 = wr(mul(s17, c.coefficient[677]) >> 14);
  const i32 v18 = wr(v17 + (mul(m[226], c.coefficient[678]) >> 14));
  c.hist[0][0] = v16; c.hist[0][1] = v16; c.hist[0][2] = v16; c.hist[1][0] = v18; c.hist[1][1] = v17; c.hist[1][2] = v14;
}
const u32 c1p39k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xcbb, 0x20be, 0x100c0, 0xedf, 0x30e2, 0x110e4, 0x2f9, 0x12cbf, 0xbb, 0xbc, 0xbe, 0x13ee3, 0x10df, 0x10e0, 0x10e2, 0x12c00, 0x100be, 0x13e00, 0x110e2};
void c1p39k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[187] = sat(a2);
  const i32 v1 = wr(mul(m[190], c.coefficient[661]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[192], c.coefficient[662]) >> 14));
  const i32 s3 = m[223] = sat(b0);
  const i32 v4 = wr(mul(m[226], c.coefficient[664]) >> 15);
  const i32 v5 = wr(v4 + (mul(m[228], c.coefficient[665]) >> 14));
  const i32 s6 = m[249] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s7 = m[191] = sat(v2); const i32 v7 = wr(mul(s7, 16384) >> 14);
  const i32 v8 = wr(v7 + (mul(m[187], c.coefficient[668]) >> 15));
  const i32 v9 = wr(v8 + (mul(m[188], c.coefficient[669]) >> 15));
  const i32 v10 = wr(v9 + (mul(m[190], c.coefficient[670]) >> 14));
  const i32 s11 = m[227] = sat(v5); const i32 v11 = wr(mul(s11, 16384) >> 14);
  const i32 v12 = wr(v11 + (mul(m[223], c.coefficient[672]) >> 15));
  const i32 v13 = wr(v12 + (mul(m[224], c.coefficient[673]) >> 15));
  const i32 v14 = wr(v13 + (mul(m[226], c.coefficient[674]) >> 14));
  const i32 s15 = m[0] = sat(v10); const i32 v15 = wr(mul(s15, 17680) >> 14);
  const i32 v16 = wr(v15 + (mul(m[190], c.coefficient[676]) >> 14));
  const i32 s17 = m[0] = sat(v14); const i32 v17 = wr(mul(s17, c.coefficient[677]) >> 14);
  const i32 v18 = wr(v17 + (mul(m[226], c.coefficient[678]) >> 14));
  c.hist[0][0] = v16; c.hist[0][1] = v16; c.hist[0][2] = v16; c.hist[1][0] = v18; c.hist[1][1] = v17; c.hist[1][2] = v14;
}
const u32 c1p39k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xcbb, 0x20be, 0x100c0, 0xedf, 0x30e2, 0x110e4, 0x2f9, 0x12cbf, 0xbb, 0xbc, 0x100be, 0x13ee3, 0x10df, 0x10e0, 0x110e2, 0x12c00, 0x100be, 0x13e00, 0x110e2};
void c1p39k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[187] = sat(a2);
  const i32 v1 = wr(mul(m[190], c.coefficient[661]) >> 14);
  const i32 v2 = wr(v1 + (mul(m[192], c.coefficient[662]) >> 14));
  const i32 s3 = m[223] = sat(b0);
  const i32 v4 = wr(mul(m[226], c.coefficient[664]) >> 14);
  const i32 v5 = wr(v4 + (mul(m[228], c.coefficient[665]) >> 14));
  const i32 s6 = m[249] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s7 = m[191] = sat(v2); const i32 v7 = wr(mul(s7, 16384) >> 14);
  const i32 v8 = wr(v7 + (mul(m[187], c.coefficient[668]) >> 15));
  const i32 v9 = wr(v8 + (mul(m[188], c.coefficient[669]) >> 15));
  const i32 v10 = wr(v9 + (mul(m[190], c.coefficient[670]) >> 15));
  const i32 s11 = m[227] = sat(v5); const i32 v11 = wr(mul(s11, 16384) >> 14);
  const i32 v12 = wr(v11 + (mul(m[223], c.coefficient[672]) >> 15));
  const i32 v13 = wr(v12 + (mul(m[224], c.coefficient[673]) >> 15));
  const i32 v14 = wr(v13 + (mul(m[226], c.coefficient[674]) >> 15));
  const i32 s15 = m[0] = sat(v10); const i32 v15 = wr(mul(s15, 17680) >> 14);
  const i32 v16 = wr(v15 + (mul(m[190], c.coefficient[676]) >> 14));
  const i32 s17 = m[0] = sat(v14); const i32 v17 = wr(mul(s17, c.coefficient[677]) >> 14);
  const i32 v18 = wr(v17 + (mul(m[226], c.coefficient[678]) >> 14));
  c.hist[0][0] = v16; c.hist[0][1] = v16; c.hist[0][2] = v16; c.hist[1][0] = v18; c.hist[1][1] = v17; c.hist[1][2] = v14;
}
const u32 c1p39k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xcbb, 0x120be, 0x100c0, 0xedf, 0x130e2, 0x110e4, 0x2f9, 0x12cbf, 0xbb, 0xbc, 0xbe, 0x13ee3, 0x10df, 0x10e0, 0x10e2, 0x12c00, 0x100be, 0x13e00, 0x110e2};
const i16 c1p39c[] = {0, 0, 0, 0, 0, 0, 0, 16384, 0, 0, 0, 16384, 0, 0, 0, 17680, 0, 0, 0};
const u32 c1p39f[] = {0x77736};
const CspKind c1p39[] = {{c1p39k0w, c1p39c, c1p39k0}, {c1p39k1w, c1p39c, c1p39k1}, {c1p39k2w, c1p39c, c1p39k2}};
// chip 1, words 679 to 681
void c1p40k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[189] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[679]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[187], 32767) >> 15));
  const i32 s2 = m[225] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[681]) >> 15);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][0] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p40k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2cbd, 0xbb, 0x3ee1};
void c1p40k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[189] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[679]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[187], 32767) >> 15));
  const i32 s2 = m[225] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[681]) >> 14);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][0] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p40k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12cbd, 0xbb, 0x13ee1};
void c1p40k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[189] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[679]) >> 13);
  const i32 v1 = wr(v0 + (mul(m[187], 32767) >> 15));
  const i32 s2 = m[225] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[681]) >> 13);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][0] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p40k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x22cbd, 0xbb, 0x23ee1};
void c1p40k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[189] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[679]) >> 11);
  const i32 v1 = wr(v0 + (mul(m[187], 32767) >> 15));
  const i32 s2 = m[225] = sat(b0); const i32 v2 = wr(mul(s2, c.coefficient[681]) >> 11);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][0] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p40k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x32cbd, 0xbb, 0x33ee1};
const i16 c1p40c[] = {0, 32767, 0};
const u32 c1p40f[] = {0x5};
const CspKind c1p40[] = {{c1p40k0w, c1p40c, c1p40k0}, {c1p40k1w, c1p40c, c1p40k1}, {c1p40k2w, c1p40c, c1p40k2}, {c1p40k3w, c1p40c, c1p40k3}};
// chip 1, words 682 to 694
void c1p41k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(b0 + (mul(m[223], 32767) >> 15));
  const i32 s1 = m[282] = sat(a1);
  const i32 v2 = wr(mul(0x400000, 32767) >> 14);
  const i32 s3 = m[283] = sat(v0);
  const i32 s5 = m[0] = sat(v2); const i32 v5 = wr(mul(s5, 23) >> 15);
  const i32 v6 = wr(v5 + (mul(m[232], 32745) >> 15));
  const i32 s9 = sat(v6); c.multiplier[0] = s9;
  const i32 v10 = wr(mul(m[282], (c.multiplier[0] >> 8)) >> 15);
  const i32 v11 = wr(mul(m[283], (c.multiplier[0] >> 8)) >> 15);
  const i32 s12 = m[231] = sat(v6);
  c.hist[0][0] = v11; c.hist[0][1] = v11; c.hist[0][2] = v10; c.hist[1][0] = v6; c.hist[1][1] = v6; c.hist[1][2] = v6;
}
const u32 c1p41k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x10df, 0xd1a, 0x52002, 0xf1b, 0, 0x43c00, 0x410e8, 0, 0, 0x78e, 0xc11a, 0xc11b, 0xee7};
const i16 c1p41c[] = {32767, 0, 32767, 0, 0, 23, 32745, 0, 0, 0, 6, 6, 0};
const u32 c1p41f[] = {0x0};
const CspKind c1p41[] = {{c1p41k0w, c1p41c, c1p41k0}};
// chip 1, words 695 to 695
void c1p42k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[15] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p42k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc0f};
void c1p42k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[16] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p42k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc10};
void c1p42k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[20] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p42k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc14};
void c1p42k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[24] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p42k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc18};
void c1p42k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[32] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p42k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc20};
const i16 c1p42c[] = {0};
const u32 c1p42f[] = {0x0};
const CspKind c1p42[] = {{c1p42k0w, c1p42c, c1p42k0}, {c1p42k1w, c1p42c, c1p42k1}, {c1p42k2w, c1p42c, c1p42k2}, {c1p42k3w, c1p42c, c1p42k3}, {c1p42k4w, c1p42c, c1p42k4}};
// chip 1, words 696 to 696
void c1p43k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[15] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p43k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40c0f};
void c1p43k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[18] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p43k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40c12};
void c1p43k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[22] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p43k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40c16};
void c1p43k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[26] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p43k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40c1a};
void c1p43k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[33] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c1p43k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40c21};
const i16 c1p43c[] = {0};
const u32 c1p43f[] = {0x0};
const CspKind c1p43[] = {{c1p43k0w, c1p43c, c1p43k0}, {c1p43k1w, c1p43c, c1p43k1}, {c1p43k2w, c1p43c, c1p43k2}, {c1p43k3w, c1p43c, c1p43k3}, {c1p43k4w, c1p43c, c1p43k4}};
// chip 1, words 697 to 767
void c1p44k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(0x400000, 32767) >> 14);
  const i32 s2 = m[250] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s3 = m[0] = sat(v0); const i32 v3 = wr(mul(s3, 23) >> 15);
  const i32 v4 = wr(v3 + (mul(m[285], 32745) >> 15));
  const i32 s7 = sat(v4); c.multiplier[0] = s7;
  const i32 v8 = wr(mul(m[32], (c.multiplier[0] >> 8)) >> 15);
  const i32 s9 = m[284] = sat(v4);
  const i32 s12 = m[32] = sat(v8); const i32 v12 = wr(mul(s12, c.faderFactor) >> 15);
  const i32 s15 = sat(v12); c.serialOut[16] = s15;
  const i32 v16 = wr(mul(m[33], (c.multiplier[0] >> 8)) >> 15);
  const i32 s19 = m[33] = sat(v16); const i32 v19 = wr(mul(s19, c.faderFactor) >> 15);
  const i32 v20 = 0;
  const i32 s22 = sat(v19); c.serialOut[17] = s22;
  const i32 s23 = m[13] = sat(v20);
  const i32 s24 = m[15] = sat(v20);
  const i32 s25 = m[3] = sat(v20);
  const i32 s26 = m[4] = sat(v20);
  const i32 s27 = m[5] = sat(v20);
  const i32 s34 = m[251] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  const i32 s64 = m[252] = c.parallel[c.parallelAt]; c.parallelAt = (c.parallelAt + 1) & 31;
  c.hist[0][0] = v20; c.hist[0][1] = v20; c.hist[0][2] = v20; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c1p44k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12002, 0, 0x2fa, 0x42c00, 0x4011d, 0, 0, 0x786, 0x4c020, 0x40d1c, 0, 0x40000, 0x4cc20, 0, 0, 0x407c0, 0x4c021, 0, 0, 0x4cc21, 0x2000, 0, 0x7c1, 0xc0d, 0xc0f, 0xc03, 0x40c04, 0x40c05, 0x40000, 0x40000, 0x40000, 0x40000, 0, 0x40000, 0x402fb, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0x40000, 0, 0x40000, 0x402fc, 0x40000, 0x40000, 0x40000, 0x40000, 0, 0};
const i16 c1p44c[] = {32767, 0, 0, 23, 32745, 0, 0, 0, 6, 0, 0, 0, 1, 0, 0, 0, 6, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
const u32 c1p44f[] = {0x0, 0x0, 0x0};
const CspKind c1p44[] = {{c1p44k0w, c1p44c, c1p44k0}};
const CspPart parts1[] = {{0, 84, 1, c1p0, c1p0f}, {84, 143, 1, c1p1, c1p1f}, {143, 239, 1, c1p2, c1p2f}, {239, 242, 8, c1p3, c1p3f}, {242, 244, 9, c1p4, c1p4f}, {244, 254, 2, c1p5, c1p5f}, {254, 256, 8, c1p6, c1p6f}, {256, 259, 4, c1p7, c1p7f}, {259, 260, 4, c1p8, c1p8f}, {260, 265, 4, c1p9, c1p9f}, {265, 267, 4, c1p10, c1p10f}, {267, 287, 1, c1p11, c1p11f}, {287, 291, 5, c1p12, c1p12f}, {291, 292, 6, c1p13, c1p13f}, {292, 317, 2, c1p14, c1p14f}, {317, 327, 4, c1p15, c1p15f}, {327, 347, 2, c1p16, c1p16f}, {347, 358, 5, c1p17, c1p17f}, {358, 368, 2, c1p18, c1p18f}, {368, 370, 5, c1p19, c1p19f}, {370, 372, 5, c1p20, c1p20f}, {372, 408, 1, c1p21, c1p21f}, {408, 409, 5, c1p22, c1p22f}, {409, 411, 5, c1p23, c1p23f}, {411, 440, 1, c1p24, c1p24f}, {440, 535, 1, c1p25, c1p25f}, {535, 536, 5, c1p26, c1p26f}, {536, 538, 5, c1p27, c1p27f}, {538, 554, 1, c1p28, c1p28f}, {554, 561, 5, c1p29, c1p29f}, {561, 577, 3, c1p30, c1p30f}, {577, 584, 5, c1p31, c1p31f}, {584, 600, 3, c1p32, c1p32f}, {600, 607, 6, c1p33, c1p33f}, {607, 622, 3, c1p34, c1p34f}, {622, 629, 6, c1p35, c1p35f}, {629, 645, 3, c1p36, c1p36f}, {645, 652, 5, c1p37, c1p37f}, {652, 660, 3, c1p38, c1p38f}, {660, 679, 3, c1p39, c1p39f}, {679, 682, 4, c1p40, c1p40f}, {682, 695, 1, c1p41, c1p41f}, {695, 696, 5, c1p42, c1p42f}, {696, 697, 5, c1p43, c1p43f}, {697, 768, 1, c1p44, c1p44f}};
// chip 2, words 0 to 27
void c2p0k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(c.serialIn[16], 16384) >> 14);
  const i32 s3 = m[3] = sat(v0);
  const i32 v4 = wr(mul(c.serialIn[17], 16384) >> 14);
  const i32 s7 = m[4] = sat(v4);
  const i32 v13 = 0;
  const i32 s16 = m[5] = sat(v13);
  const i32 s17 = m[6] = sat(v13);
  const i32 v18 = wr(mul(m[3], 16384) >> 15);
  const i32 v19 = wr(v18 + (mul(m[4], 16384) >> 15));
  const i32 s22 = m[0] = sat(v19); const i32 v22 = wr(mul(s22, c.coefficient[22]) >> 15);
  const i32 s25 = m[0] = sat(v22); const i32 v25 = wr(mul(s25, 16384) >> 15);
  c.hist[0][0] = v25; c.hist[0][1] = v25; c.hist[0][2] = v25; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p0k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x127a0, 0, 0, 0xc03, 0x127a1, 0, 0, 0xc04, 0, 0, 0, 0, 0, 0x2000, 0, 0, 0xc05, 0xc06, 0x2003, 0x4, 0, 0, 0x2c00, 0, 0, 0x2c00, 0, 0};
const i16 c2p0c[] = {16384, 0, 0, 0, 16384, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 16384, 16384, 0, 0, 0, 0, 0, 16384, 0, 0};
const u32 c2p0f[] = {0x400000};
const CspKind c2p0[] = {{c2p0k0w, c2p0c, c2p0k0}};
// chip 2, words 28 to 28
void c2p1k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[16] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c2p1k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc10};
void c2p1k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[18] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c2p1k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc12};
void c2p1k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[20] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c2p1k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc14};
const i16 c2p1c[] = {0};
const u32 c2p1f[] = {0x0};
const CspKind c2p1[] = {{c2p1k0w, c2p1c, c2p1k0}, {c2p1k1w, c2p1c, c2p1k1}, {c2p1k2w, c2p1c, c2p1k2}};
// chip 2, words 29 to 88
void c2p2k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(negative(m[31], 32767) >> 15);
  const i32 v1 = wr(mul(m[33], 32767) >> 15);
  const i32 v2 = wr(v1 + (mul(m[35], c.coefficient[31]) >> 15));
  const i32 s3 = m[0] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[32]) >> 15);
  const i32 v4 = wr(v3 + (mul(0x400000, c.coefficient[33]) >> 11));
  const i32 s5 = sat(v2); c.eramWrite = s5;
  c.tapLatch = c.tap; const i32 s7 = nar(v4); c.tap = (v4 & ~0xffffff) | (s7 & 0xffffff); c.multiplier[0] = (s7 & 0x3ff) << 13; c.multiplier[1] = s7;
  const i32 v8 = wr(mul(m[17], 32704) >> 15);
  const i32 v9 = wr(v8 + (mul(m[27], 16384) >> 14));
  c.eramData = c.eramWrite; const i32 v10 = wr(mul(m[31], 16384) >> 14);
  const i32 v11 = wr(v10 + (mul(0x8000, c.coefficient[40]) >> 15));
  e[(c.eramAt + c.address[31]) & mask] = c.eramData & c.wordMask; const i32 s12 = m[32] = sat(v9); const i32 v12 = wr(mul(s12, -128) >> 15);
  const i32 v13 = wr(v12 + (mul(m[27], 16384) >> 14));
  const i32 s14 = m[30] = nar(v11);
  c.tapLatch = c.tap;
  const i32 s16 = m[26] = sat(v13);
  c.eramData = c.eramWrite; const i32 v18 = wr(absolute(m[31], 32767) >> 15);
  { const u32 x = (((u32(c.tapLatch) & 0xffffc00) >> 10) + (c.address[39] & 1) + c.eramAt) & mask; c.eramRead = e[x]; } const i32 s19 = m[496] = c.eramRead; const i32 v19 = wr(mul(s19, between(c.multiplier[0])) >> 15);
  c.tapLatch = c.tap;
  const i32 s21 = m[0] = sat(v18); const i32 v21 = wr(mul(s21, c.coefficient[50]) >> 15);
  const i32 v22 = wr(v21 + (mul(0x400000, c.coefficient[51]) >> 11));
  c.eramData = c.eramWrite;
  { const u32 x = (((u32(c.tapLatch) & 0xffffc00) >> 10) + (c.address[44] & 1) + c.eramAt) & mask; c.eramRead = e[x]; } const i32 s24 = m[496] = c.eramRead; const i32 v24 = wr(v19 + (mul(s24, (c.multiplier[0] >> 8)) >> 15));
  const i32 s25 = nar(v22); c.tap = (v22 & ~0xffffff) | (s25 & 0xffffff); c.multiplier[0] = (s25 & 0x3ff) << 13; c.multiplier[1] = s25;
  const i32 s27 = m[37] = sat(v24); const i32 v27 = wr(mul(s27, 32704) >> 15);
  const i32 v28 = wr(v27 + (mul(m[29], 16384) >> 14));
  const i32 s31 = m[34] = sat(v28); const i32 v31 = wr(mul(s31, -128) >> 15);
  const i32 v32 = wr(v31 + (mul(m[29], 16384) >> 14));
  c.tapLatch = c.tap;
  const i32 s35 = m[28] = sat(v32);
  c.eramData = c.eramWrite; const i32 v36 = wr(mul(0x400000, c.coefficient[65]) >> 14);
  { const u32 x = (((u32(c.tapLatch) & 0xffffc00) >> 10) + (c.address[57] & 1) + c.eramAt) & mask; c.eramRead = e[x]; } const i32 s37 = m[496] = c.eramRead; const i32 v37 = wr(mul(s37, between(c.multiplier[0])) >> 15);
  c.tapLatch = c.tap; const i32 v38 = wr(mul(m[37], c.coefficient[67]) >> 15);
  const i32 s39 = m[0] = sat(v36); const i32 v39 = wr(mul(s39, 23) >> 15);
  const i32 v40 = wr(v39 + (mul(m[41], 32745) >> 15));
  c.eramData = c.eramWrite; const i32 s41 = m[37] = sat(v38);
  { const u32 x = (((u32(c.tapLatch) & 0xffffc00) >> 10) + (c.address[62] & 1) + c.eramAt) & mask; c.eramRead = e[x]; } const i32 s42 = m[496] = c.eramRead; const i32 v42 = wr(v37 + (mul(s42, (c.multiplier[0] >> 8)) >> 15));
  const i32 s43 = m[40] = sat(v40);
  const i32 s44 = sat(v40); c.multiplier[1] = s44;
  const i32 s45 = m[36] = sat(v42); const i32 v45 = wr(mul(s45, c.coefficient[74]) >> 15);
  const i32 v46 = wr(mul(m[37], (c.multiplier[1] >> 8)) >> 15);
  const i32 s48 = m[36] = sat(v45); const i32 v48 = wr(mul(s48, (c.multiplier[1] >> 8)) >> 15);
  const i32 s49 = m[37] = sat(v46); const i32 v49 = wr(mul(s49, 16384) >> 14);
  const i32 s51 = m[36] = sat(v48); const i32 v51 = wr(mul(s51, 16384) >> 14);
  const i32 s52 = m[6] = sat(v49);
  const i32 s54 = m[5] = sat(v51);
  const i32 v55 = wr(mul(m[36], 16384) >> 15);
  const i32 v56 = wr(v55 + (mul(m[37], 16384) >> 15));
  const i32 v57 = wr(v56 + (mul(m[32], 32767) >> 15));
  const i32 v58 = wr(mul(m[32], (c.multiplier[1] >> 8)) >> 15);
  c.hist[0][0] = v57; c.hist[0][1] = v57; c.hist[0][2] = v57; c.hist[1][0] = v58; c.hist[1][1] = v58; c.hist[1][2] = v49;
}
const u32 c2p2k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x601f, 0x2021, 0x480023, 0x2c00, 0x30002, 0x783, 0, 0x585, 0x2011, 0x1001b, 0xc9201f, 0x1, 0x2c20, 0x1001b, 0x81e, 0xc80000, 0xc1a, 0, 0x801f, 0xc7f0, 0, 0x3c00, 0x31002, 0, 0xe7f0, 0x58d, 0, 0x3c25, 0xc9101d, 0, 0, 0x3e22, 0x1101d, 0xc80000, 0, 0xe1c, 0x13002, 0xc7f0, 0x3025, 0x3e00, 0x1029, 0xe25, 0xe7f0, 0xe28, 0x78f, 0x2c24, 0xd025, 0, 0xcc24, 0x13e25, 0, 0x12c24, 0xe06, 0, 0xc05, 0x2024, 0x25, 0x20, 0xd020, 0};
const i16 c2p2c[] = {32767, 32767, 0, 0, 0, 0, 0, 0, 32704, 16384, 16384, 0, -128, 16384, 0, 0, 0, 0, 32767, 2, 0, 0, 0, 0, 6, 0, 0, 32704, 16384, 0, 0, -128, 16384, 0, 0, 0, 0, 2, 0, 23, 32745, 0, 6, 0, 0, 0, 7, 0, 7, 16384, 0, 16384, 0, 0, 0, 16384, 16384, 32767, 7, 0};
const u32 c2p2f[] = {0x60081c, 0x2050};
const CspKind c2p2[] = {{c2p2k0w, c2p2c, c2p2k0}};
// chip 2, words 89 to 89
void c2p3k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[15] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c2p3k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc0f};
void c2p3k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[18] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c2p3k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc12};
void c2p3k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[20] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c2p3k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc14};
const i16 c2p3c[] = {0};
const u32 c2p3f[] = {0x0};
const CspKind c2p3[] = {{c2p3k0w, c2p3c, c2p3k0}, {c2p3k1w, c2p3c, c2p3k1}, {c2p3k2w, c2p3c, c2p3k2}};
// chip 2, words 90 to 124
void c2p4k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[32] = sat(b2);
  const i32 v1 = wr(mul(m[19], 32704) >> 15);
  const i32 v2 = wr(v1 + (mul(m[43], 16384) >> 14));
  const i32 v4 = wr(mul(0x400000, c.coefficient[94]) >> 14);
  const i32 s5 = m[47] = sat(v2); const i32 v5 = wr(mul(s5, -128) >> 15);
  const i32 v6 = wr(v5 + (mul(m[43], 16384) >> 14));
  c.tapLatch = c.tap; const i32 s7 = m[0] = sat(v4); const i32 v7 = wr(mul(s7, 23) >> 15);
  const i32 v8 = wr(v7 + (mul(m[49], 32745) >> 15));
  const i32 s9 = m[42] = sat(v6);
  c.eramData = c.eramWrite; const i32 v10 = wr(mul(m[45], 16384) >> 14);
  { const u32 x = (c.eramAt + c.address[92]) & mask; c.eramRead = e[x]; } const i32 s11 = m[498] = c.eramRead; const i32 v11 = wr(v10 + (mul(s11, 32704) >> 15));
  c.tapLatch = c.tap; const i32 s12 = sat(v8); c.multiplier[1] = s12;
  const i32 s13 = m[48] = sat(v8);
  const i32 s14 = m[46] = sat(v11); const i32 v14 = wr(mul(s14, -128) >> 15);
  c.eramData = c.eramWrite; const i32 v15 = wr(v14 + (mul(m[45], 16384) >> 14));
  { const u32 x = (c.eramAt + c.address[97]) & mask; c.eramRead = e[x]; } const i32 s16 = m[496] = c.eramRead; const i32 v16 = wr(mul(s16, c.coefficient[106]) >> 15);
  c.tapLatch = c.tap; const i32 v17 = wr(v16 + (mul(m[498], c.coefficient[107]) >> 15));
  const i32 s18 = m[44] = sat(v15);
  c.eramData = c.eramWrite; const i32 v20 = wr(mul(m[498], c.coefficient[110]) >> 15);
  { const u32 x = (c.eramAt + c.address[102]) & mask; c.eramRead = e[x]; } const i32 s21 = m[497] = c.eramRead; const i32 v21 = wr(v20 + (mul(s21, c.coefficient[111]) >> 15));
  const i32 s22 = m[496] = sat(v17); const i32 v22 = wr(mul(s22, (c.multiplier[1] >> 8)) >> 15);
  const i32 v23 = wr(v22 + (mul(m[5], 16384) >> 14));
  const i32 s24 = m[497] = sat(v21); const i32 v24 = wr(mul(s24, (c.multiplier[1] >> 8)) >> 15);
  const i32 v25 = wr(v24 + (mul(m[6], 16384) >> 14));
  const i32 s26 = m[5] = sat(v23);
  const i32 v27 = wr(mul(m[496], (c.multiplier[1] >> 8)) >> 15);
  const i32 v28 = wr(mul(m[497], (c.multiplier[1] >> 8)) >> 15);
  const i32 s29 = m[6] = sat(v25);
  const i32 s30 = m[496] = sat(v27); const i32 v30 = wr(mul(s30, 16384) >> 15);
  const i32 s31 = m[497] = sat(v28); const i32 v31 = wr(v30 + (mul(s31, 16384) >> 15));
  const i32 v32 = wr(v31 + (mul(m[47], 32767) >> 15));
  const i32 v33 = wr(mul(m[47], (c.multiplier[1] >> 8)) >> 15);
  const i32 v34 = wr(v33 + (mul(m[46], c.coefficient[124]) >> 15));
  c.hist[0][0] = v32; c.hist[0][1] = v32; c.hist[0][2] = v32; c.hist[1][0] = v34; c.hist[1][1] = v33; c.hist[1][2] = v25;
}
const u32 c2p4k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xe20, 0x2013, 0x9002b, 0, 0x13002, 0x2c2f, 0x1002b, 0x83e00, 0x1031, 0xc2a, 0x1202d, 0x7f2, 0x8078f, 0xe30, 0x2c2e, 0x1002d, 0x27f0, 0x1f2, 0xc2c, 0, 0x31f2, 0x17f1, 0xcdf0, 0x10005, 0xdff1, 0x11006, 0xc05, 0xc1f0, 0xc1f1, 0xe06, 0x2df0, 0xdf1, 0x2f, 0xd02f, 0x48102e};
const i16 c2p4c[] = {0, 32704, 16384, 0, 0, -128, 16384, 23, 32745, 0, 16384, 32704, 0, 0, -128, 16384, 0, 0, 0, 0, 0, 0, 7, 16384, 7, 16384, 0, 7, 7, 0, 16384, 16384, 32767, 7, 0};
const u32 c2p4f[] = {0x330010, 0x4};
const CspKind c2p4[] = {{c2p4k0w, c2p4c, c2p4k0}};
// chip 2, words 125 to 125
void c2p5k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[15] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c2p5k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0x480000, 0xc0f};
void c2p5k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[16] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c2p5k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0x480000, 0xc10};
void c2p5k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[20] = sat(a2);
  c.hist[0][1] = a0; c.hist[0][2] = a1; c.hist[1][1] = b0; c.hist[1][2] = b1;
}
const u32 c2p5k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0x480000, 0xc14};
const i16 c2p5c[] = {0};
const u32 c2p5f[] = {0x0};
const CspKind c2p5[] = {{c2p5k0w, c2p5c, c2p5k0}, {c2p5k1w, c2p5c, c2p5k1}, {c2p5k2w, c2p5c, c2p5k2}};
// chip 2, words 126 to 140
void c2p6k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = sat(b1); c.eramWrite = s1;
  const i32 v2 = wr(mul(0x400000, c.coefficient[128]) >> 14);
  c.tapLatch = c.tap;
  const i32 v4 = wr(mul(0x400000, c.coefficient[130]) >> 14);
  const i32 s5 = m[0] = sat(v2); const i32 v5 = wr(mul(s5, 23) >> 15);
  c.eramData = c.eramWrite; const i32 v6 = wr(v5 + (mul(m[77], 32745) >> 15));
  const i32 s7 = m[0] = sat(v4); const i32 v7 = wr(mul(s7, 23) >> 15);
  e[(c.eramAt + c.address[124]) & mask] = c.eramData & c.wordMask; const i32 v8 = wr(v7 + (mul(m[79], 32745) >> 15));
  const i32 s9 = sat(v6); c.multiplier[0] = s9;
  const i32 s10 = m[76] = sat(v6);
  const i32 s11 = sat(v8); c.multiplier[1] = s11;
  const i32 s12 = m[78] = sat(v8);
  const i32 v13 = wr(mul(m[21], (c.multiplier[0] >> 8)) >> 15);
  c.hist[0][0] = v13; c.hist[0][1] = v13; c.hist[0][2] = v6; c.hist[1][0] = v8; c.hist[1][1] = v8; c.hist[1][2] = v8;
}
const u32 c2p6k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0x78b, 0x12002, 0, 0x13002, 0x2c00, 0x4d, 0x3e00, 0x104f, 0x786, 0xc4c, 0x78f, 0xe4e, 0xc015, 0};
const i16 c2p6c[] = {0, 0, 0, 0, 0, 23, 32745, 23, 32745, 0, 0, 0, 0, 6, 0};
const u32 c2p6f[] = {0x14};
const CspKind c2p6[] = {{c2p6k0w, c2p6c, c2p6k0}};
// chip 2, words 141 to 144
void c2p7k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[0] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[142]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[143]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p7k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2c00, 0, 0};
void c2p7k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[0] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[142]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[84], c.coefficient[143]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p7k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2c00, 0x54, 0};
void c2p7k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[0] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[142]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[84], c.coefficient[143]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p7k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2c00, 0x10054, 0};
void c2p7k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[80] = sat(a1); const i32 v1 = wr(mul(s1, c.factor(142)) >> 15);
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[143]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p7k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xcc50, 0, 0};
void c2p7k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[0] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[142]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[84], c.coefficient[143]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p7k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0x2c00, 0x10054, 0};
void c2p7k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[80] = sat(a1); const i32 v1 = wr(mul(s1, c.factor(142)) >> 15);
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[143]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p7k5w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0xcc50, 0, 0};
void c2p7k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[80] = sat(a1); const i32 v1 = wr(mul(s1, c.factor(142)) >> 15);
  const i32 v2 = wr(v1 + (mul(m[84], c.coefficient[143]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p7k6w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0xcc50, 0x10054, 0};
const i16 c2p7c[] = {0, 0, 0, 0};
const u32 c2p7f[] = {0x6};
const CspKind c2p7[] = {{c2p7k0w, c2p7c, c2p7k0}, {c2p7k1w, c2p7c, c2p7k1}, {c2p7k2w, c2p7c, c2p7k2}, {c2p7k3w, c2p7c, c2p7k3}, {c2p7k4w, c2p7c, c2p7k4}, {c2p7k5w, c2p7c, c2p7k5}, {c2p7k6w, c2p7c, c2p7k6}};
// chip 2, words 145 to 147
void c2p8k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[80] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[146]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[147]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p8k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2c50, 0};
void c2p8k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[80] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[146]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[84], c.coefficient[147]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p8k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2c50, 0x54};
void c2p8k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[80] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[146]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[84], c.coefficient[147]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p8k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2c50, 0x10054};
void c2p8k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[146]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[147]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p8k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0};
void c2p8k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[83] = sat(a2);
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[146]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[147]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p8k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xc53, 0x80000, 0};
void c2p8k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s1 = m[80] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[146]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[84], c.coefficient[147]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p8k5w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x2c50, 0x10054};
void c2p8k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[83] = sat(a2);
  c.tapLatch = c.tap; const i32 s1 = m[0] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[146]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[84], c.coefficient[147]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p8k6w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0xc53, 0x2c00, 0x10054};
void c2p8k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[83] = sat(a2);
  c.tapLatch = c.tap; const i32 s1 = m[80] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[146]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[84], c.coefficient[147]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p8k7w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0xc53, 0x2c50, 0x10054};
void c2p8k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[83] = sat(a2);
  c.tapLatch = c.tap; const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[146]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[147]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p8k8w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0xc53, 0x80000, 0};
void c2p8k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[83] = sat(a2);
  c.tapLatch = c.tap; const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[146]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[84], c.coefficient[147]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p8k9w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0xc53, 0x80000, 0x10054};
const i16 c2p8c[] = {0, 0, 0};
const u32 c2p8f[] = {0x6};
const CspKind c2p8[] = {{c2p8k0w, c2p8c, c2p8k0}, {c2p8k1w, c2p8c, c2p8k1}, {c2p8k2w, c2p8c, c2p8k2}, {c2p8k3w, c2p8c, c2p8k3}, {c2p8k4w, c2p8c, c2p8k4}, {c2p8k5w, c2p8c, c2p8k5}, {c2p8k6w, c2p8c, c2p8k6}, {c2p8k7w, c2p8c, c2p8k7}, {c2p8k8w, c2p8c, c2p8k8}, {c2p8k9w, c2p8c, c2p8k9}};
// chip 2, words 148 to 152
void c2p9k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s2 = m[496] = c.eramRead;
  const i32 v3 = wr(a0 + (mul(m[0], c.coefficient[151]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p9k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p9k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s2 = m[496] = c.eramRead;
  const i32 v3 = wr(a0 + (mul(m[0], c.coefficient[151]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p9k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0x7f0, 0x80000, 0};
void c2p9k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s2 = m[83] = sat(a0);
  const i32 v3 = wr(mul(m[80], c.factor(151)) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p9k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0xc53, 0xc050, 0};
void c2p9k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s2 = m[83] = sat(a0);
  const i32 v3 = wr(a0 + (mul(m[0], c.coefficient[151]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p9k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0xc53, 0x80000, 0};
void c2p9k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s2 = m[496] = c.eramRead;
  c.tapLatch = c.tap; const i32 v3 = wr(a0 + (mul(m[0], c.coefficient[151]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p9k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p9k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[141]) & mask; c.eramRead = e[x]; } const i32 s2 = m[83] = sat(a0);
  const i32 v3 = wr(mul(m[80], c.factor(151)) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p9k5w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0xc53, 0xc050, 0};
void c2p9k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[141]) & mask; c.eramRead = e[x]; } const i32 s2 = m[496] = c.eramRead;
  c.tapLatch = c.tap; const i32 v3 = wr(mul(m[80], c.factor(151)) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p9k6w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0xc050, 0};
void c2p9k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[141]) & mask; c.eramRead = e[x]; } const i32 s2 = m[496] = c.eramRead;
  c.tapLatch = c.tap; const i32 v3 = wr(a0 + (mul(m[0], c.coefficient[151]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p9k7w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p9k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[141]) & mask; c.eramRead = e[x]; } const i32 s2 = m[83] = sat(a0);
  c.tapLatch = c.tap; const i32 v3 = wr(mul(m[80], c.factor(151)) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p9k8w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0xc53, 0xc050, 0};
void c2p9k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[141]) & mask; c.eramRead = e[x]; } const i32 s2 = m[83] = sat(a0);
  c.tapLatch = c.tap; const i32 v3 = wr(mul(m[80], c.factor(151)) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p9k9w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0xc53, 0xc050, 0};
const i16 c2p9c[] = {0, 0, 0, 0, 0};
const u32 c2p9f[] = {0x8};
const CspKind c2p9[] = {{c2p9k0w, c2p9c, c2p9k0}, {c2p9k1w, c2p9c, c2p9k1}, {c2p9k2w, c2p9c, c2p9k2}, {c2p9k3w, c2p9c, c2p9k3}, {c2p9k4w, c2p9c, c2p9k4}, {c2p9k5w, c2p9c, c2p9k5}, {c2p9k6w, c2p9c, c2p9k6}, {c2p9k7w, c2p9c, c2p9k7}, {c2p9k8w, c2p9c, c2p9k8}, {c2p9k9w, c2p9c, c2p9k9}};
// chip 2, words 153 to 155
void c2p10k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v1 = wr(mul(m[496], c.coefficient[154]) >> 14);
  const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[155]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p10k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0x121f0, 0x7f1};
void c2p10k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 v1 = wr(mul(m[496], c.coefficient[154]) >> 14);
  const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[155]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p10k1w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0x121f0, 0x7f1};
void c2p10k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s1 = m[85] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[154]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[86], c.coefficient[155]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p10k2w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x2c55, 0x56};
void c2p10k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s1 = m[85] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[154]) >> 15);
  const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[155]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p10k3w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x2c55, 0x7f1};
void c2p10k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 v1 = wr(mul(m[496], c.coefficient[154]) >> 14);
  const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[155]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p10k4w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x121f0, 0x7f1};
void c2p10k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s1 = m[85] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[154]) >> 14);
  const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[155]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p10k5w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x12c55, 0x7f1};
void c2p10k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 v1 = wr(mul(m[496], c.coefficient[154]) >> 14);
  const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[155]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p10k6w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0x121f0, 0x7f1};
void c2p10k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s1 = m[85] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[154]) >> 15);
  { const u32 x = (c.eramAt + c.address[146]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[86], c.coefficient[155]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p10k7w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0x2c55, 0x56};
void c2p10k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v1 = wr(mul(m[496], c.coefficient[154]) >> 15);
  { const u32 x = (c.eramAt + c.address[146]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[86], c.coefficient[155]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p10k8w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x21f0, 0x56};
void c2p10k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s1 = m[85] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[154]) >> 15);
  { const u32 x = (c.eramAt + c.address[146]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[86], c.coefficient[155]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p10k9w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x2c55, 0x56};
void c2p10k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s1 = m[240] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[154]) >> 15);
  { const u32 x = (c.eramAt + c.address[146]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[86], c.coefficient[155]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p10k10w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x2cf0, 0x56};
void c2p10k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v1 = wr(mul(m[496], c.coefficient[154]) >> 14);
  { const u32 x = (c.eramAt + c.address[146]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[86], c.coefficient[155]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p10k11w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x121f0, 0x56};
void c2p10k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v1 = wr(mul(m[496], c.coefficient[154]) >> 14);
  { const u32 x = (c.eramAt + c.address[146]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[241], c.coefficient[155]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p10k12w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x121f0, 0xf1};
void c2p10k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v1 = wr(mul(m[496], c.coefficient[154]) >> 14);
  { const u32 x = (c.eramAt + c.address[146]) & mask; c.eramRead = e[x]; } const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[155]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p10k13w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x121f0, 0x7f1};
void c2p10k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s1 = m[85] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[154]) >> 15);
  { const u32 x = (c.eramAt + c.address[146]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[86], c.coefficient[155]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p10k14w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0x2c55, 0x56};
void c2p10k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  c.eramData = c.eramWrite; const i32 s1 = m[85] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[154]) >> 15);
  { const u32 x = (c.eramAt + c.address[146]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[86], c.coefficient[155]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p10k15w[] = {0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x2c55, 0x56};
const i16 c2p10c[] = {0, 0, 0};
const u32 c2p10f[] = {0x6};
const CspKind c2p10[] = {{c2p10k0w, c2p10c, c2p10k0}, {c2p10k1w, c2p10c, c2p10k1}, {c2p10k2w, c2p10c, c2p10k2}, {c2p10k3w, c2p10c, c2p10k3}, {c2p10k4w, c2p10c, c2p10k4}, {c2p10k5w, c2p10c, c2p10k5}, {c2p10k6w, c2p10c, c2p10k6}, {c2p10k7w, c2p10c, c2p10k7}, {c2p10k8w, c2p10c, c2p10k8}, {c2p10k9w, c2p10c, c2p10k9}, {c2p10k10w, c2p10c, c2p10k10}, {c2p10k11w, c2p10c, c2p10k11}, {c2p10k12w, c2p10c, c2p10k12}, {c2p10k13w, c2p10c, c2p10k13}, {c2p10k14w, c2p10c, c2p10k14}, {c2p10k15w, c2p10c, c2p10k15}};
// chip 2, words 156 to 158
void c2p11k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[156]) >> 15));
  const i32 s2 = m[84] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[158]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k0w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c54};
void c2p11k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[156]) >> 15));
  { const u32 x = (c.eramAt + c.address[148]) & mask; c.eramRead = e[x]; }
  const i32 s2 = m[84] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[158]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k1w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0x2c54};
void c2p11k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[88], c.coefficient[156]) >> 15));
  { const u32 x = (c.eramAt + c.address[148]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap; const i32 s2 = m[84] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[158]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k2w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x58, 0, 0x2c54};
void c2p11k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[88], c.coefficient[156]) >> 15));
  { const u32 x = (c.eramAt + c.address[148]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead;
  c.tapLatch = c.tap; const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[158]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k3w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x58, 0x7f0, 0};
void c2p11k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[88], c.coefficient[156]) >> 15));
  { const u32 x = (c.eramAt + c.address[148]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead;
  c.tapLatch = c.tap; const i32 s2 = m[84] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[158]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k4w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x58, 0x7f0, 0x2c54};
void c2p11k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[88], c.coefficient[156]) >> 15));
  { const u32 x = (c.eramAt + c.address[148]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead;
  c.tapLatch = c.tap; const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[158]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k5w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x58, 0x7f0, 0x80000};
void c2p11k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[156]) >> 15));
  { const u32 x = (c.eramAt + c.address[148]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap; const i32 s2 = m[84] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[158]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k6w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0x2c54};
void c2p11k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[156]) >> 15));
  { const u32 x = (c.eramAt + c.address[148]) & mask; c.eramRead = e[x]; }
  const i32 s2 = m[84] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[158]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k7w[] = {0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c54};
void c2p11k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[88], c.coefficient[156]) >> 15));
  const i32 s1 = m[496] = c.eramRead;
  c.tapLatch = c.tap; const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[158]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k8w[] = {0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0x58, 0x7f0, 0x80000};
void c2p11k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[156]) >> 15));
  const i32 s1 = m[496] = c.eramRead;
  const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[158]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k9w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0x7f0, 0x80000};
void c2p11k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[88], c.coefficient[156]) >> 15));
  const i32 s1 = m[496] = c.eramRead;
  const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[158]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k10w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x58, 0x7f0, 0x80000};
void c2p11k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[156]) >> 15));
  const i32 s2 = m[84] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[158]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k11w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c54};
void c2p11k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[156]) >> 15));
  const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[158]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k12w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000};
void c2p11k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[156]) >> 15));
  const i32 v2 = wr(v0 + (mul(m[84], c.coefficient[158]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k13w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80054};
void c2p11k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[156]) >> 15));
  const i32 s2 = m[84] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[158]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k14w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x82c54};
void c2p11k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[156]) >> 15));
  const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[158]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k15w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x700, 0x80000};
void c2p11k16(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[156]) >> 15));
  const i32 s1 = m[496] = c.eramRead;
  const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[158]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k16w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x7f0, 0x80000};
void c2p11k17(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[88], c.coefficient[156]) >> 15));
  const i32 s1 = m[496] = c.eramRead;
  c.tapLatch = c.tap; const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[158]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k17w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0x58, 0x7f0, 0x80000};
void c2p11k18(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[88], c.coefficient[156]) >> 15));
  { const u32 x = (c.eramAt + c.address[148]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead;
  c.tapLatch = c.tap; const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[158]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p11k18w[] = {0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x58, 0x7f0, 0x80000};
const i16 c2p11c[] = {0, 0, 0};
const u32 c2p11f[] = {0x5};
const CspKind c2p11[] = {{c2p11k0w, c2p11c, c2p11k0}, {c2p11k1w, c2p11c, c2p11k1}, {c2p11k2w, c2p11c, c2p11k2}, {c2p11k3w, c2p11c, c2p11k3}, {c2p11k4w, c2p11c, c2p11k4}, {c2p11k5w, c2p11c, c2p11k5}, {c2p11k6w, c2p11c, c2p11k6}, {c2p11k7w, c2p11c, c2p11k7}, {c2p11k8w, c2p11c, c2p11k8}, {c2p11k9w, c2p11c, c2p11k9}, {c2p11k10w, c2p11c, c2p11k10}, {c2p11k11w, c2p11c, c2p11k11}, {c2p11k12w, c2p11c, c2p11k12}, {c2p11k13w, c2p11c, c2p11k13}, {c2p11k14w, c2p11c, c2p11k14}, {c2p11k15w, c2p11c, c2p11k15}, {c2p11k16w, c2p11c, c2p11k16}, {c2p11k17w, c2p11c, c2p11k17}, {c2p11k18w, c2p11c, c2p11k18}};
// chip 2, words 159 to 161
void c2p12k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[497], 16384) >> 14));
  const i32 s1 = m[498] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[160]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[161]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p12k0w[] = {0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f1, 0x7f2, 0x80000};
void c2p12k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[497], 16384) >> 14));
  const i32 s1 = m[498] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[160]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[161]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p12k1w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0x101f1, 0x7f2, 0x80000};
void c2p12k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[497], 16384) >> 14));
  const i32 s1 = m[498] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[160]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[161]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p12k2w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x101f1, 0x7f2, 0x80000};
void c2p12k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[87] = sat(a2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[160]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(mul(m[496], c.coefficient[161]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p12k3w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x13c57, 0, 0x21f0};
void c2p12k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[87] = sat(a2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[160]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[161]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p12k4w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x13c57, 0, 0x80000};
void c2p12k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[87] = sat(a2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[160]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[240], c.coefficient[161]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p12k5w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x13c57, 0, 0x800f0};
void c2p12k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[87] = sat(a2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  const i32 s1 = m[498] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[160]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[161]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p12k6w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x13c57, 0x7f2, 0x80000};
void c2p12k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[497], 16384) >> 14));
  const i32 s1 = m[498] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[160]) >> 15));
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[161]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p12k7w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0x101f1, 0x7f2, 0x80000};
void c2p12k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[87] = sat(a2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  { const u32 x = (c.eramAt + c.address[151]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[160]) >> 15));
  const i32 v2 = wr(mul(m[496], c.coefficient[161]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p12k8w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0x13c57, 0, 0x21f0};
void c2p12k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[497], 16384) >> 14));
  { const u32 x = (c.eramAt + c.address[151]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[160]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(mul(m[496], c.coefficient[161]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p12k9w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f1, 0, 0x21f0};
void c2p12k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[497], 16384) >> 14));
  { const u32 x = (c.eramAt + c.address[151]) & mask; c.eramRead = e[x]; } const i32 s1 = m[498] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[160]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(mul(m[496], c.coefficient[161]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p12k10w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f1, 0x7f2, 0x21f0};
void c2p12k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[497], 16384) >> 14));
  { const u32 x = (c.eramAt + c.address[151]) & mask; c.eramRead = e[x]; } const i32 s1 = m[498] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[160]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[161]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p12k11w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f1, 0x7f2, 0x80000};
void c2p12k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[87] = sat(a2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  { const u32 x = (c.eramAt + c.address[151]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[160]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(mul(m[496], c.coefficient[161]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p12k12w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x13c57, 0, 0x21f0};
void c2p12k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[241] = sat(a2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  { const u32 x = (c.eramAt + c.address[151]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[160]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(mul(m[496], c.coefficient[161]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p12k13w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x13cf1, 0, 0x21f0};
void c2p12k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[87] = sat(a2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  { const u32 x = (c.eramAt + c.address[151]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[160]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(mul(m[496], c.coefficient[161]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p12k14w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0x13c57, 0, 0x21f0};
void c2p12k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[87] = sat(a2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  { const u32 x = (c.eramAt + c.address[151]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[160]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(mul(m[496], c.coefficient[161]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p12k15w[] = {0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x13c57, 0, 0x21f0};
const i16 c2p12c[] = {16384, 0, 0};
const u32 c2p12f[] = {0x6};
const CspKind c2p12[] = {{c2p12k0w, c2p12c, c2p12k0}, {c2p12k1w, c2p12c, c2p12k1}, {c2p12k2w, c2p12c, c2p12k2}, {c2p12k3w, c2p12c, c2p12k3}, {c2p12k4w, c2p12c, c2p12k4}, {c2p12k5w, c2p12c, c2p12k5}, {c2p12k6w, c2p12c, c2p12k6}, {c2p12k7w, c2p12c, c2p12k7}, {c2p12k8w, c2p12c, c2p12k8}, {c2p12k9w, c2p12c, c2p12k9}, {c2p12k10w, c2p12c, c2p12k10}, {c2p12k11w, c2p12c, c2p12k11}, {c2p12k12w, c2p12c, c2p12k12}, {c2p12k13w, c2p12c, c2p12k13}, {c2p12k14w, c2p12c, c2p12k14}, {c2p12k15w, c2p12c, c2p12k15}};
// chip 2, words 162 to 164
void c2p13k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[497] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[162]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[163]) >> 15));
  const i32 s2 = m[102] = sat(b0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[164]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p13k0w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f1, 0x80000, 0xe66};
void c2p13k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[497] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[162]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[163]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = m[102] = sat(b0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[164]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p13k1w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0x7f1, 0x80000, 0xe66};
void c2p13k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[162]) >> 15));
  const i32 s1 = m[85] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[163]) >> 15);
  c.eramData = c.eramWrite; const i32 s2 = m[102] = sat(b0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[164]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p13k2w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c55, 0xe66};
void c2p13k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[162]) >> 15));
  const i32 s1 = m[85] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[163]) >> 15);
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[498], c.coefficient[164]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p13k3w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c55, 0x101f2};
void c2p13k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[162]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[163]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = m[102] = sat(b0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[164]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p13k4w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0xe66};
void c2p13k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[256], c.coefficient[162]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[163]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = m[102] = sat(b0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[164]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p13k5w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x700, 0x80000, 0xe66};
void c2p13k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[497] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[162]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[163]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = m[102] = sat(b0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[164]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p13k6w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x7f1, 0x80000, 0xe66};
void c2p13k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[497] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[162]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[163]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = m[102] = sat(b0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[164]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p13k7w[] = {0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0x7f1, 0x80000, 0xe66};
void c2p13k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[153]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[162]) >> 15));
  const i32 s1 = m[85] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[163]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[498], c.coefficient[164]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p13k8w[] = {0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0x2c55, 0x101f2};
void c2p13k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[153]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[162]) >> 15));
  c.tapLatch = c.tap; const i32 s1 = m[85] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[163]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[498], c.coefficient[164]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p13k9w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x2c55, 0x101f2};
void c2p13k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[153]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[241], c.coefficient[162]) >> 15));
  c.tapLatch = c.tap; const i32 s1 = m[85] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[163]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[498], c.coefficient[164]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p13k10w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0xf1, 0x2c55, 0x101f2};
void c2p13k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[153]) & mask; c.eramRead = e[x]; } const i32 s0 = m[497] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[162]) >> 15));
  c.tapLatch = c.tap; const i32 s1 = m[85] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[163]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[498], c.coefficient[164]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p13k11w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f1, 0x2c55, 0x101f2};
void c2p13k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[153]) & mask; c.eramRead = e[x]; } const i32 s0 = m[497] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[162]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[163]) >> 15));
  const i32 s2 = m[102] = sat(b0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[164]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p13k12w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f1, 0x80000, 0xe66};
void c2p13k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[153]) & mask; c.eramRead = e[x]; } const i32 s0 = m[497] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[162]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[163]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[498], c.coefficient[164]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p13k13w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f1, 0x80000, 0x101f2};
void c2p13k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[153]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[162]) >> 15));
  c.tapLatch = c.tap; const i32 s1 = m[85] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[163]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[498], c.coefficient[164]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p13k14w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0x2c55, 0x101f2};
void c2p13k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[153]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[162]) >> 15));
  const i32 s1 = m[85] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[163]) >> 15);
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[498], c.coefficient[164]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p13k15w[] = {0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c55, 0x101f2};
const i16 c2p13c[] = {0, 0, 0};
const u32 c2p13f[] = {0x7};
const CspKind c2p13[] = {{c2p13k0w, c2p13c, c2p13k0}, {c2p13k1w, c2p13c, c2p13k1}, {c2p13k2w, c2p13c, c2p13k2}, {c2p13k3w, c2p13c, c2p13k3}, {c2p13k4w, c2p13c, c2p13k4}, {c2p13k5w, c2p13c, c2p13k5}, {c2p13k6w, c2p13c, c2p13k6}, {c2p13k7w, c2p13c, c2p13k7}, {c2p13k8w, c2p13c, c2p13k8}, {c2p13k9w, c2p13c, c2p13k9}, {c2p13k10w, c2p13c, c2p13k10}, {c2p13k11w, c2p13c, c2p13k11}, {c2p13k12w, c2p13c, c2p13k12}, {c2p13k13w, c2p13c, c2p13k13}, {c2p13k14w, c2p13c, c2p13k14}, {c2p13k15w, c2p13c, c2p13k15}};
// chip 2, words 165 to 167
void c2p14k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[165]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[166]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k0w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f3, 0x80000, 0};
void c2p14k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[165]) >> 15));
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[166]) >> 15));
  { const u32 x = (c.eramAt + c.address[158]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k1w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x7f3, 0x80000, 0};
void c2p14k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[165]) >> 15));
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[166]) >> 15));
  { const u32 x = (c.eramAt + c.address[158]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k2w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x7f3, 0x80000, 0};
void c2p14k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[103] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[165]) >> 15);
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[497], c.coefficient[166]) >> 14));
  { const u32 x = (c.eramAt + c.address[158]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k3w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c67, 0x101f1, 0};
void c2p14k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[103] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[165]) >> 15);
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[497], c.coefficient[166]) >> 14));
  { const u32 x = (c.eramAt + c.address[158]) & mask; c.eramRead = e[x]; } const i32 s2 = m[498] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k4w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c67, 0x101f1, 0x7f2};
void c2p14k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[103] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[165]) >> 15);
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[166]) >> 15));
  { const u32 x = (c.eramAt + c.address[158]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k5w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c67, 0x80000, 0};
void c2p14k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[103] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[165]) >> 15);
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[241], c.coefficient[166]) >> 15));
  { const u32 x = (c.eramAt + c.address[158]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k6w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c67, 0x800f1, 0};
void c2p14k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[165]) >> 15));
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[166]) >> 15));
  { const u32 x = (c.eramAt + c.address[158]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k7w[] = {0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0x7f3, 0x80000, 0};
void c2p14k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[156]) & mask; c.eramRead = e[x]; } const i32 s0 = m[103] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[165]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[497], c.coefficient[166]) >> 14));
  const i32 s2 = m[498] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k8w[] = {0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0x2c67, 0x101f1, 0x7f2};
void c2p14k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[156]) & mask; c.eramRead = e[x]; } const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[165]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[166]) >> 14));
  const i32 s2 = m[498] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k9w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f3, 0x10000, 0x7f2};
void c2p14k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[156]) & mask; c.eramRead = e[x]; } const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[165]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[256], c.coefficient[166]) >> 14));
  const i32 s2 = m[498] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k10w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f3, 0x10100, 0x7f2};
void c2p14k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[156]) & mask; c.eramRead = e[x]; } const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[165]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[497], c.coefficient[166]) >> 14));
  const i32 s2 = m[498] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k11w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f3, 0x101f1, 0x7f2};
void c2p14k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[156]) & mask; c.eramRead = e[x]; } const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[165]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[166]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k12w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f3, 0x80000, 0};
void c2p14k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[156]) & mask; c.eramRead = e[x]; } const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[165]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[166]) >> 15));
  const i32 s2 = m[498] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k13w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f3, 0x80000, 0x7f2};
void c2p14k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[156]) & mask; c.eramRead = e[x]; } const i32 s0 = m[103] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[165]) >> 15);
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[497], c.coefficient[166]) >> 14));
  const i32 s2 = m[498] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k14w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x2c67, 0x101f1, 0x7f2};
void c2p14k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[156]) & mask; c.eramRead = e[x]; } const i32 s0 = m[103] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[165]) >> 15);
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[497], c.coefficient[166]) >> 14));
  const i32 s2 = m[498] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k15w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0x2c67, 0x101f1, 0x7f2};
void c2p14k16(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[156]) & mask; c.eramRead = e[x]; } const i32 s0 = m[103] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[165]) >> 15);
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[497], c.coefficient[166]) >> 14));
  { const u32 x = (c.eramAt + c.address[158]) & mask; c.eramRead = e[x]; } const i32 s2 = m[498] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[167]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p14k16w[] = {0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c67, 0x101f1, 0x7f2};
const i16 c2p14c[] = {0, 0, 0};
const u32 c2p14f[] = {0x7};
const CspKind c2p14[] = {{c2p14k0w, c2p14c, c2p14k0}, {c2p14k1w, c2p14c, c2p14k1}, {c2p14k2w, c2p14c, c2p14k2}, {c2p14k3w, c2p14c, c2p14k3}, {c2p14k4w, c2p14c, c2p14k4}, {c2p14k5w, c2p14c, c2p14k5}, {c2p14k6w, c2p14c, c2p14k6}, {c2p14k7w, c2p14c, c2p14k7}, {c2p14k8w, c2p14c, c2p14k8}, {c2p14k9w, c2p14c, c2p14k9}, {c2p14k10w, c2p14c, c2p14k10}, {c2p14k11w, c2p14c, c2p14k11}, {c2p14k12w, c2p14c, c2p14k12}, {c2p14k13w, c2p14c, c2p14k13}, {c2p14k14w, c2p14c, c2p14k14}, {c2p14k15w, c2p14c, c2p14k15}, {c2p14k16w, c2p14c, c2p14k16}};
// chip 2, words 168 to 170
void c2p15k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[168]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[169]) >> 15));
  const i32 s2 = m[104] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[170]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k0w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c68};
void c2p15k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[168]) >> 15));
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[169]) >> 15));
  { const u32 x = (c.eramAt + c.address[161]) & mask; c.eramRead = e[x]; } const i32 s2 = m[104] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[170]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k1w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0x2c68};
void c2p15k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[86] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[168]) >> 15);
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[169]) >> 15));
  { const u32 x = (c.eramAt + c.address[161]) & mask; c.eramRead = e[x]; } const i32 s2 = m[104] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[170]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k2w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c56, 0, 0x2c68};
void c2p15k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[86] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[168]) >> 15);
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[243], c.coefficient[169]) >> 15));
  { const u32 x = (c.eramAt + c.address[161]) & mask; c.eramRead = e[x]; } const i32 s2 = m[104] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[170]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k3w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c56, 0xf3, 0x2c68};
void c2p15k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[86] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[168]) >> 15);
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[499], c.coefficient[169]) >> 14));
  { const u32 x = (c.eramAt + c.address[161]) & mask; c.eramRead = e[x]; } const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[170]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k4w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c56, 0x101f3, 0x7f4};
void c2p15k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[86] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[168]) >> 15);
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[499], c.coefficient[169]) >> 14));
  { const u32 x = (c.eramAt + c.address[161]) & mask; c.eramRead = e[x]; } const i32 s2 = m[104] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[170]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k5w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c56, 0x101f3, 0x2c68};
void c2p15k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[86] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[168]) >> 15);
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[499], c.coefficient[169]) >> 14));
  { const u32 x = (c.eramAt + c.address[161]) & mask; c.eramRead = e[x]; } const i32 s2 = m[244] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[170]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k6w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c56, 0x101f3, 0x2cf4};
void c2p15k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[168]) >> 15));
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[169]) >> 15));
  { const u32 x = (c.eramAt + c.address[161]) & mask; c.eramRead = e[x]; } const i32 s2 = m[104] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[170]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k7w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0x2c68};
void c2p15k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[86] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[168]) >> 15);
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[169]) >> 15));
  { const u32 x = (c.eramAt + c.address[161]) & mask; c.eramRead = e[x]; } const i32 s2 = m[104] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[170]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k8w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x82c56, 0, 0x2c68};
void c2p15k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[168]) >> 15));
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[169]) >> 15));
  { const u32 x = (c.eramAt + c.address[161]) & mask; c.eramRead = e[x]; } const i32 s2 = m[104] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[170]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k9w[] = {0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c68};
void c2p15k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[86] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[168]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[499], c.coefficient[169]) >> 14));
  const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[170]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k10w[] = {0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0x2c56, 0x101f3, 0x7f4};
void c2p15k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s0 = m[86] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[168]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[499], c.coefficient[169]) >> 14));
  const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[170]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k11w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x2c56, 0x101f3, 0x7f4};
void c2p15k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[168]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[169]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[360], c.coefficient[170]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k12w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x768};
void c2p15k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[168]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[169]) >> 15));
  const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[170]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k13w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x7f4};
void c2p15k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[168]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[169]) >> 15));
  const i32 s2 = m[104] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[170]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k14w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c68};
void c2p15k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[168]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[499], c.coefficient[169]) >> 14));
  const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[170]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k15w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x101f3, 0x7f4};
void c2p15k16(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s0 = m[86] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[168]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[499], c.coefficient[169]) >> 14));
  const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[170]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k16w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0x2c56, 0x101f3, 0x7f4};
void c2p15k17(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[86] = sat(a2); const i32 v0 = wr(mul(s0, c.coefficient[168]) >> 15);
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[499], c.coefficient[169]) >> 14));
  { const u32 x = (c.eramAt + c.address[161]) & mask; c.eramRead = e[x]; } const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[170]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p15k17w[] = {0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c56, 0x101f3, 0x7f4};
const i16 c2p15c[] = {0, 0, 0};
const u32 c2p15f[] = {0x7};
const CspKind c2p15[] = {{c2p15k0w, c2p15c, c2p15k0}, {c2p15k1w, c2p15c, c2p15k1}, {c2p15k2w, c2p15c, c2p15k2}, {c2p15k3w, c2p15c, c2p15k3}, {c2p15k4w, c2p15c, c2p15k4}, {c2p15k5w, c2p15c, c2p15k5}, {c2p15k6w, c2p15c, c2p15k6}, {c2p15k7w, c2p15c, c2p15k7}, {c2p15k8w, c2p15c, c2p15k8}, {c2p15k9w, c2p15c, c2p15k9}, {c2p15k10w, c2p15c, c2p15k10}, {c2p15k11w, c2p15c, c2p15k11}, {c2p15k12w, c2p15c, c2p15k12}, {c2p15k13w, c2p15c, c2p15k13}, {c2p15k14w, c2p15c, c2p15k14}, {c2p15k15w, c2p15c, c2p15k15}, {c2p15k16w, c2p15c, c2p15k16}, {c2p15k17w, c2p15c, c2p15k17}};
// chip 2, words 171 to 173
void c2p16k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[171]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[172]) >> 15));
  const i32 s2 = m[87] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[173]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p16k0w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c57};
void c2p16k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[171]) >> 15));
  { const u32 x = (c.eramAt + c.address[163]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[172]) >> 15));
  const i32 s2 = m[87] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[173]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p16k1w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0x2c57};
void c2p16k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[498], c.coefficient[171]) >> 14));
  { const u32 x = (c.eramAt + c.address[163]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[172]) >> 15));
  c.tapLatch = c.tap; const i32 s2 = m[87] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[173]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p16k2w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f2, 0, 0x2c57};
void c2p16k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[498], c.coefficient[171]) >> 14));
  { const u32 x = (c.eramAt + c.address[163]) & mask; c.eramRead = e[x]; } const i32 s1 = m[499] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[172]) >> 15));
  c.tapLatch = c.tap; const i32 s2 = m[87] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[173]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p16k3w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f2, 0x7f3, 0x2c57};
void c2p16k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[498], c.coefficient[171]) >> 14));
  { const u32 x = (c.eramAt + c.address[163]) & mask; c.eramRead = e[x]; } const i32 s1 = m[499] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[172]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[173]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p16k4w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f2, 0x7f3, 0x80000};
void c2p16k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[171]) >> 15));
  { const u32 x = (c.eramAt + c.address[163]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[172]) >> 15));
  c.tapLatch = c.tap; const i32 s2 = m[87] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[173]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p16k5w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0x2c57};
void c2p16k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[171]) >> 15));
  { const u32 x = (c.eramAt + c.address[163]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[172]) >> 15));
  const i32 s2 = m[87] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[173]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p16k6w[] = {0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c57};
void c2p16k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[498], c.coefficient[171]) >> 14));
  const i32 s1 = m[499] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[172]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[173]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p16k7w[] = {0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f2, 0x7f3, 0x80000};
void c2p16k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[256], c.coefficient[171]) >> 14));
  const i32 s1 = m[499] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[172]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[173]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p16k8w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x10100, 0x7f3, 0x80000};
void c2p16k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[498], c.coefficient[171]) >> 14));
  const i32 s1 = m[499] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[172]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[173]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p16k9w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x101f2, 0x7f3, 0x80000};
void c2p16k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[171]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[172]) >> 15));
  const i32 s2 = m[87] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[173]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p16k10w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c57};
void c2p16k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[171]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[172]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[173]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p16k11w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000};
void c2p16k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[171]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[172]) >> 15));
  const i32 s2 = m[87] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[173]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p16k12w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x82c57};
void c2p16k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[171]) >> 15));
  const i32 s1 = m[499] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[172]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[173]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p16k13w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x7f3, 0x80000};
void c2p16k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[498], c.coefficient[171]) >> 14));
  const i32 s1 = m[499] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[172]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[173]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p16k14w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0x101f2, 0x7f3, 0x80000};
void c2p16k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[498], c.coefficient[171]) >> 14));
  { const u32 x = (c.eramAt + c.address[163]) & mask; c.eramRead = e[x]; } const i32 s1 = m[499] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[172]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[173]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p16k15w[] = {0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f2, 0x7f3, 0x80000};
const i16 c2p16c[] = {0, 0, 0};
const u32 c2p16f[] = {0x7};
const CspKind c2p16[] = {{c2p16k0w, c2p16c, c2p16k0}, {c2p16k1w, c2p16c, c2p16k1}, {c2p16k2w, c2p16c, c2p16k2}, {c2p16k3w, c2p16c, c2p16k3}, {c2p16k4w, c2p16c, c2p16k4}, {c2p16k5w, c2p16c, c2p16k5}, {c2p16k6w, c2p16c, c2p16k6}, {c2p16k7w, c2p16c, c2p16k7}, {c2p16k8w, c2p16c, c2p16k8}, {c2p16k9w, c2p16c, c2p16k9}, {c2p16k10w, c2p16c, c2p16k10}, {c2p16k11w, c2p16c, c2p16k11}, {c2p16k12w, c2p16c, c2p16k12}, {c2p16k13w, c2p16c, c2p16k13}, {c2p16k14w, c2p16c, c2p16k14}, {c2p16k15w, c2p16c, c2p16k15}};
// chip 2, words 174 to 176
void c2p17k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[500], c.coefficient[174]) >> 14));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[176]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k0w[] = {0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f4, 0x27f0, 0x80000};
void c2p17k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[500], c.coefficient[174]) >> 14));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[176]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k1w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0x101f4, 0x27f0, 0x80000};
void c2p17k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[174]) >> 15));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[176]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k2w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x27f0, 0x80000};
void c2p17k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[174]) >> 15));
  const i32 s1 = m[105] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[499], c.coefficient[176]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k3w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c69, 0x101f3};
void c2p17k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[174]) >> 15));
  const i32 s1 = m[105] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[176]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k4w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c69, 0x80000};
void c2p17k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[500], c.coefficient[174]) >> 14));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[176]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k5w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x101f4, 0x27f0, 0x80000};
void c2p17k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[500], c.coefficient[174]) >> 14));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[176]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k6w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0x101f4, 0x27f0, 0x80000};
void c2p17k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[174]) >> 15));
  { const u32 x = (c.eramAt + c.address[166]) & mask; c.eramRead = e[x]; } const i32 s1 = m[105] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[499], c.coefficient[176]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k7w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0x2c69, 0x101f3};
void c2p17k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[174]) >> 15));
  { const u32 x = (c.eramAt + c.address[166]) & mask; c.eramRead = e[x]; } const i32 s1 = m[105] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[499], c.coefficient[176]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k8w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x2c69, 0x101f3};
void c2p17k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[244], c.coefficient[174]) >> 15));
  { const u32 x = (c.eramAt + c.address[166]) & mask; c.eramRead = e[x]; } const i32 s1 = m[105] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[499], c.coefficient[176]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k9w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0xf4, 0x2c69, 0x101f3};
void c2p17k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[500], c.coefficient[174]) >> 14));
  { const u32 x = (c.eramAt + c.address[166]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[176]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k10w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f4, 0x27f0, 0x10000};
void c2p17k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[500], c.coefficient[174]) >> 14));
  { const u32 x = (c.eramAt + c.address[166]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[256], c.coefficient[176]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k11w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f4, 0x27f0, 0x10100};
void c2p17k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[500], c.coefficient[174]) >> 14));
  { const u32 x = (c.eramAt + c.address[166]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[499], c.coefficient[176]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k12w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f4, 0x27f0, 0x101f3};
void c2p17k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[500], c.coefficient[174]) >> 14));
  { const u32 x = (c.eramAt + c.address[166]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[176]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k13w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f4, 0x27f0, 0x80000};
void c2p17k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[500], c.coefficient[174]) >> 14));
  { const u32 x = (c.eramAt + c.address[166]) & mask; c.eramRead = e[x]; } const i32 s1 = m[105] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[499], c.coefficient[176]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k14w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f4, 0x2c69, 0x101f3};
void c2p17k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[174]) >> 15));
  { const u32 x = (c.eramAt + c.address[166]) & mask; c.eramRead = e[x]; } const i32 s1 = m[105] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[499], c.coefficient[176]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k15w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0x2c69, 0x101f3};
void c2p17k16(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[174]) >> 15));
  { const u32 x = (c.eramAt + c.address[166]) & mask; c.eramRead = e[x]; } const i32 s1 = m[105] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[175]) >> 15);
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[499], c.coefficient[176]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p17k16w[] = {0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c69, 0x101f3};
const i16 c2p17c[] = {0, 0, 0};
const u32 c2p17f[] = {0x7};
const CspKind c2p17[] = {{c2p17k0w, c2p17c, c2p17k0}, {c2p17k1w, c2p17c, c2p17k1}, {c2p17k2w, c2p17c, c2p17k2}, {c2p17k3w, c2p17c, c2p17k3}, {c2p17k4w, c2p17c, c2p17k4}, {c2p17k5w, c2p17c, c2p17k5}, {c2p17k6w, c2p17c, c2p17k6}, {c2p17k7w, c2p17c, c2p17k7}, {c2p17k8w, c2p17c, c2p17k8}, {c2p17k9w, c2p17c, c2p17k9}, {c2p17k10w, c2p17c, c2p17k10}, {c2p17k11w, c2p17c, c2p17k11}, {c2p17k12w, c2p17c, c2p17k12}, {c2p17k13w, c2p17c, c2p17k13}, {c2p17k14w, c2p17c, c2p17k14}, {c2p17k15w, c2p17c, c2p17k15}, {c2p17k16w, c2p17c, c2p17k16}};
// chip 2, words 177 to 179
void c2p18k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(mul(s0, c.coefficient[177]) >> 15);
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[98], c.coefficient[178]) >> 15));
  const i32 s2 = m[101] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p18k0w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x27f0, 0x80062, 0xc65};
void c2p18k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(mul(s0, c.coefficient[177]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[98], c.coefficient[178]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = m[101] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p18k1w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0x27f0, 0x80062, 0xc65};
void c2p18k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[88] = sat(a2); const i32 v0 = wr(a0 + (mul(s0, c.coefficient[177]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[178]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p18k2w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc58, 0, 0};
void c2p18k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[88] = sat(a2); const i32 v0 = wr(a0 + (mul(s0, c.coefficient[177]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[178]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = m[101] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p18k3w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc58, 0, 0xc65};
void c2p18k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[88] = sat(a2); const i32 v0 = wr(a0 + (mul(s0, c.coefficient[177]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[178]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = m[101] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p18k4w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc58, 0x80000, 0xc65};
void c2p18k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[88] = sat(a2); const i32 v0 = wr(a0 + (mul(s0, c.coefficient[177]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[98], c.coefficient[178]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = m[101] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p18k5w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc58, 0x80062, 0xc65};
void c2p18k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[344], c.coefficient[177]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[98], c.coefficient[178]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = m[101] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p18k6w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x2758, 0x80062, 0xc65};
void c2p18k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(mul(s0, c.coefficient[177]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[98], c.coefficient[178]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = m[101] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p18k7w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x27f0, 0x80062, 0xc65};
void c2p18k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(mul(s0, c.coefficient[177]) >> 15);
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[98], c.coefficient[178]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = m[101] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p18k8w[] = {0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0x27f0, 0x80062, 0xc65};
void c2p18k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[168]) & mask; c.eramRead = e[x]; } const i32 s0 = m[88] = sat(a2); const i32 v0 = wr(a0 + (mul(s0, c.coefficient[177]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[178]) >> 15));
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p18k9w[] = {0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0xc58, 0, 0};
void c2p18k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[168]) & mask; c.eramRead = e[x]; } const i32 s0 = m[88] = sat(a2); const i32 v0 = wr(a0 + (mul(s0, c.coefficient[177]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[178]) >> 15));
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p18k10w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0xc58, 0, 0};
void c2p18k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[168]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(mul(s0, c.coefficient[177]) >> 15);
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[178]) >> 15));
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p18k11w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x27f0, 0, 0};
void c2p18k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[168]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(mul(s0, c.coefficient[177]) >> 15);
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[98], c.coefficient[178]) >> 15));
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p18k12w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x27f0, 0x80062, 0};
void c2p18k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[168]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(mul(s0, c.coefficient[177]) >> 15);
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[98], c.coefficient[178]) >> 15));
  const i32 s2 = m[101] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p18k13w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x27f0, 0x80062, 0xc65};
void c2p18k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[168]) & mask; c.eramRead = e[x]; } const i32 s0 = m[88] = sat(a2); const i32 v0 = wr(a0 + (mul(s0, c.coefficient[177]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[178]) >> 15));
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p18k14w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0xc58, 0, 0};
void c2p18k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[168]) & mask; c.eramRead = e[x]; } const i32 s0 = m[88] = sat(a2); const i32 v0 = wr(a0 + (mul(s0, c.coefficient[177]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[178]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p18k15w[] = {0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc58, 0, 0};
const i16 c2p18c[] = {0, 0, 0};
const u32 c2p18f[] = {0x3};
const CspKind c2p18[] = {{c2p18k0w, c2p18c, c2p18k0}, {c2p18k1w, c2p18c, c2p18k1}, {c2p18k2w, c2p18c, c2p18k2}, {c2p18k3w, c2p18c, c2p18k3}, {c2p18k4w, c2p18c, c2p18k4}, {c2p18k5w, c2p18c, c2p18k5}, {c2p18k6w, c2p18c, c2p18k6}, {c2p18k7w, c2p18c, c2p18k7}, {c2p18k8w, c2p18c, c2p18k8}, {c2p18k9w, c2p18c, c2p18k9}, {c2p18k10w, c2p18c, c2p18k10}, {c2p18k11w, c2p18c, c2p18k11}, {c2p18k12w, c2p18c, c2p18k12}, {c2p18k13w, c2p18c, c2p18k13}, {c2p18k14w, c2p18c, c2p18k14}, {c2p18k15w, c2p18c, c2p18k15}};
// chip 2, words 180 to 182
void c2p19k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[180]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[181]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[182]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p19k0w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p19k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[180]) >> 15));
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[181]) >> 15));
  { const u32 x = (c.eramAt + c.address[173]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[182]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p19k1w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p19k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[180]) >> 15));
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[181]) >> 15));
  { const u32 x = (c.eramAt + c.address[173]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[182]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p19k2w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x7f0, 0x80000, 0};
void c2p19k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[101], c.coefficient[180]) >> 14);
  c.eramData = c.eramWrite; const i32 s1 = m[97] = sat(a1); const i32 v1 = wr(v0 + (mul(s1, c.coefficient[181]) >> 15));
  { const u32 x = (c.eramAt + c.address[173]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[182]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p19k3w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x12065, 0xc61, 0};
void c2p19k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[101], c.coefficient[180]) >> 14);
  c.eramData = c.eramWrite; const i32 s1 = m[97] = sat(a1); const i32 v1 = wr(v0 + (mul(s1, c.coefficient[181]) >> 15));
  { const u32 x = (c.eramAt + c.address[173]) & mask; c.eramRead = e[x]; } const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[182]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p19k4w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x12065, 0xc61, 0x7f1};
void c2p19k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[101], c.coefficient[180]) >> 14);
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[181]) >> 15));
  { const u32 x = (c.eramAt + c.address[173]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[182]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p19k5w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x12065, 0x80000, 0};
void c2p19k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[180]) >> 15));
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[181]) >> 15));
  { const u32 x = (c.eramAt + c.address[173]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[182]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p19k6w[] = {0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p19k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[171]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(mul(m[101], c.coefficient[180]) >> 14);
  const i32 s1 = m[97] = sat(a1); const i32 v1 = wr(v0 + (mul(s1, c.coefficient[181]) >> 15));
  const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[182]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p19k7w[] = {0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0x12065, 0xc61, 0x7f1};
void c2p19k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[171]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[180]) >> 15));
  c.tapLatch = c.tap; const i32 s1 = m[0] = sat(a1); const i32 v1 = wr(v0 + (mul(s1, c.coefficient[181]) >> 15));
  const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[182]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p19k8w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0xc00, 0x7f1};
void c2p19k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[171]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[180]) >> 15));
  c.tapLatch = c.tap; const i32 s1 = m[97] = sat(a1); const i32 v1 = wr(v0 + (mul(s1, c.coefficient[181]) >> 15));
  const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[182]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p19k9w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0xc61, 0x7f1};
void c2p19k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[171]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[180]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[181]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[182]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p19k10w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p19k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[171]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[180]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[181]) >> 15));
  const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[182]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p19k11w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0x7f1};
void c2p19k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[171]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[180]) >> 14));
  c.tapLatch = c.tap; const i32 s1 = m[97] = sat(a1); const i32 v1 = wr(v0 + (mul(s1, c.coefficient[181]) >> 15));
  const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[182]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p19k12w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x107f0, 0xc61, 0x7f1};
void c2p19k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[171]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(mul(m[101], c.coefficient[180]) >> 14);
  c.tapLatch = c.tap; const i32 s1 = m[97] = sat(a1); const i32 v1 = wr(v0 + (mul(s1, c.coefficient[181]) >> 15));
  const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[182]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p19k13w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x12065, 0xc61, 0x7f1};
void c2p19k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[171]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(mul(m[101], c.coefficient[180]) >> 14);
  c.tapLatch = c.tap; const i32 s1 = m[97] = sat(a1); const i32 v1 = wr(v0 + (mul(s1, c.coefficient[181]) >> 15));
  const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[182]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p19k14w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0x12065, 0xc61, 0x7f1};
void c2p19k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[171]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(mul(m[101], c.coefficient[180]) >> 14);
  c.eramData = c.eramWrite; const i32 s1 = m[97] = sat(a1); const i32 v1 = wr(v0 + (mul(s1, c.coefficient[181]) >> 15));
  { const u32 x = (c.eramAt + c.address[173]) & mask; c.eramRead = e[x]; } const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[182]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p19k15w[] = {0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x12065, 0xc61, 0x7f1};
const i16 c2p19c[] = {0, 0, 0};
const u32 c2p19f[] = {0x7};
const CspKind c2p19[] = {{c2p19k0w, c2p19c, c2p19k0}, {c2p19k1w, c2p19c, c2p19k1}, {c2p19k2w, c2p19c, c2p19k2}, {c2p19k3w, c2p19c, c2p19k3}, {c2p19k4w, c2p19c, c2p19k4}, {c2p19k5w, c2p19c, c2p19k5}, {c2p19k6w, c2p19c, c2p19k6}, {c2p19k7w, c2p19c, c2p19k7}, {c2p19k8w, c2p19c, c2p19k8}, {c2p19k9w, c2p19c, c2p19k9}, {c2p19k10w, c2p19c, c2p19k10}, {c2p19k11w, c2p19c, c2p19k11}, {c2p19k12w, c2p19c, c2p19k12}, {c2p19k13w, c2p19c, c2p19k13}, {c2p19k14w, c2p19c, c2p19k14}, {c2p19k15w, c2p19c, c2p19k15}};
// chip 2, words 183 to 186
void c2p20k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s2 = m[106] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[185]) >> 15);
  c.eramData = c.eramWrite; const i32 v3 = wr(v2 + (mul(m[497], c.coefficient[186]) >> 14));
  c.hist[0][0] = v3; c.hist[0][1] = v2; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p20k0w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c6a, 0x101f1};
void c2p20k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[176]) & mask; c.eramRead = e[x]; } const i32 s2 = m[106] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[185]) >> 15);
  const i32 v3 = wr(v2 + (mul(m[497], c.coefficient[186]) >> 14));
  c.hist[0][0] = v3; c.hist[0][1] = v2; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p20k1w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0x2c6a, 0x101f1};
void c2p20k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[176]) & mask; c.eramRead = e[x]; } const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(a0 + (mul(s2, c.coefficient[185]) >> 15));
  c.tapLatch = c.tap; const i32 v3 = wr(v2 + (mul(m[497], c.coefficient[186]) >> 14));
  c.hist[0][0] = v3; c.hist[0][1] = v2; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p20k2w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x101f1};
void c2p20k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[176]) & mask; c.eramRead = e[x]; } const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(a0 + (mul(s2, c.coefficient[185]) >> 15));
  c.tapLatch = c.tap; const i32 v3 = wr(v2 + (mul(m[0], c.coefficient[186]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v2; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p20k3w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p20k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[176]) & mask; c.eramRead = e[x]; } const i32 s2 = m[106] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[185]) >> 15);
  c.tapLatch = c.tap; const i32 v3 = wr(v2 + (mul(m[497], c.coefficient[186]) >> 14));
  c.hist[0][0] = v3; c.hist[0][1] = v2; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p20k4w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x2c6a, 0x101f1};
void c2p20k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[176]) & mask; c.eramRead = e[x]; } const i32 s2 = m[240] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[185]) >> 15);
  c.tapLatch = c.tap; const i32 v3 = wr(v2 + (mul(m[497], c.coefficient[186]) >> 14));
  c.hist[0][0] = v3; c.hist[0][1] = v2; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p20k5w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x2cf0, 0x101f1};
void c2p20k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[176]) & mask; c.eramRead = e[x]; } const i32 s2 = m[106] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[185]) >> 15);
  c.tapLatch = c.tap; const i32 v3 = wr(v2 + (mul(m[497], c.coefficient[186]) >> 14));
  c.hist[0][0] = v3; c.hist[0][1] = v2; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p20k6w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0x2c6a, 0x101f1};
void c2p20k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[176]) & mask; c.eramRead = e[x]; } const i32 s2 = m[106] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[185]) >> 15);
  c.eramData = c.eramWrite; const i32 v3 = wr(v2 + (mul(m[497], c.coefficient[186]) >> 14));
  c.hist[0][0] = v3; c.hist[0][1] = v2; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p20k7w[] = {0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c6a, 0x101f1};
void c2p20k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(a0 + (mul(s2, c.coefficient[185]) >> 15));
  c.tapLatch = c.tap; const i32 v3 = wr(v2 + (mul(m[0], c.coefficient[186]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v2; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p20k8w[] = {0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p20k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(a0 + (mul(s2, c.coefficient[185]) >> 15));
  c.eramData = c.eramWrite; const i32 v3 = wr(v2 + (mul(m[0], c.coefficient[186]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v2; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p20k9w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x7f0, 0x80000};
void c2p20k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(a0 + (mul(s2, c.coefficient[185]) >> 15));
  c.eramData = c.eramWrite; const i32 v3 = wr(v2 + (mul(m[0], c.coefficient[186]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v2; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p20k10w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x7f0, 0x80000};
void c2p20k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s2 = m[106] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[185]) >> 15);
  c.eramData = c.eramWrite; const i32 v3 = wr(v2 + (mul(m[497], c.coefficient[186]) >> 14));
  c.hist[0][0] = v3; c.hist[0][1] = v2; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p20k11w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c6a, 0x101f1};
void c2p20k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s2 = m[106] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[185]) >> 15);
  c.eramData = c.eramWrite; const i32 v3 = wr(v2 + (mul(m[0], c.coefficient[186]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v2; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p20k12w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c6a, 0x80000};
void c2p20k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(a0 + (mul(s2, c.coefficient[185]) >> 15));
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 v3 = wr(v2 + (mul(m[0], c.coefficient[186]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v2; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p20k13w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p20k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[176]) & mask; c.eramRead = e[x]; } const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(a0 + (mul(s2, c.coefficient[185]) >> 15));
  c.tapLatch = c.tap; const i32 v3 = wr(v2 + (mul(m[0], c.coefficient[186]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v2; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p20k14w[] = {0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
const i16 c2p20c[] = {0, 0, 0, 0};
const u32 c2p20f[] = {0xc};
const CspKind c2p20[] = {{c2p20k0w, c2p20c, c2p20k0}, {c2p20k1w, c2p20c, c2p20k1}, {c2p20k2w, c2p20c, c2p20k2}, {c2p20k3w, c2p20c, c2p20k3}, {c2p20k4w, c2p20c, c2p20k4}, {c2p20k5w, c2p20c, c2p20k5}, {c2p20k6w, c2p20c, c2p20k6}, {c2p20k7w, c2p20c, c2p20k7}, {c2p20k8w, c2p20c, c2p20k8}, {c2p20k9w, c2p20c, c2p20k9}, {c2p20k10w, c2p20c, c2p20k10}, {c2p20k11w, c2p20c, c2p20k11}, {c2p20k12w, c2p20c, c2p20k12}, {c2p20k13w, c2p20c, c2p20k13}, {c2p20k14w, c2p20c, c2p20k14}};
// chip 2, words 187 to 189
void c2p21k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[498] = c.eramRead;
  c.tapLatch = c.tap;
  const i32 s2 = m[107] = sat(a0);
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p21k0w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f2, 0x80000, 0xc6b};
void c2p21k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[498] = c.eramRead;
  c.eramData = c.eramWrite; const i32 s2 = m[107] = sat(a0);
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p21k1w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0x7f2, 0x80000, 0xc6b};
void c2p21k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p21k2w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0};
void c2p21k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s2 = m[107] = sat(a0);
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p21k3w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0xc6b};
void c2p21k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s2 = m[107] = sat(a0);
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p21k4w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0xc6b};
void c2p21k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[498] = c.eramRead;
  c.eramData = c.eramWrite; const i32 s2 = m[107] = sat(a0);
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p21k5w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x7f2, 0x80000, 0xc6b};
void c2p21k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[498] = c.eramRead;
  c.tapLatch = c.tap;
  c.eramData = c.eramWrite; const i32 s2 = m[107] = sat(a0);
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p21k6w[] = {0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0x7f2, 0x80000, 0xc6b};
void c2p21k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[178]) & mask; c.eramRead = e[x]; }
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p21k7w[] = {0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0};
void c2p21k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[178]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p21k8w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0};
void c2p21k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[178]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p21k9w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0xf2, 0, 0};
void c2p21k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[178]) & mask; c.eramRead = e[x]; } const i32 s0 = m[498] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p21k10w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f2, 0, 0};
void c2p21k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[178]) & mask; c.eramRead = e[x]; } const i32 s0 = m[498] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p21k11w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f2, 0x80000, 0};
void c2p21k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[178]) & mask; c.eramRead = e[x]; } const i32 s0 = m[498] = c.eramRead;
  c.tapLatch = c.tap;
  const i32 s2 = m[107] = sat(a0);
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p21k12w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f2, 0x80000, 0xc6b};
void c2p21k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[178]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p21k13w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0};
void c2p21k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[178]) & mask; c.eramRead = e[x]; }
  c.eramData = c.eramWrite;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p21k14w[] = {0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0};
const i16 c2p21c[] = {0, 0, 0};
const u32 c2p21f[] = {0x0};
const CspKind c2p21[] = {{c2p21k0w, c2p21c, c2p21k0}, {c2p21k1w, c2p21c, c2p21k1}, {c2p21k2w, c2p21c, c2p21k2}, {c2p21k3w, c2p21c, c2p21k3}, {c2p21k4w, c2p21c, c2p21k4}, {c2p21k5w, c2p21c, c2p21k5}, {c2p21k6w, c2p21c, c2p21k6}, {c2p21k7w, c2p21c, c2p21k7}, {c2p21k8w, c2p21c, c2p21k8}, {c2p21k9w, c2p21c, c2p21k9}, {c2p21k10w, c2p21c, c2p21k10}, {c2p21k11w, c2p21c, c2p21k11}, {c2p21k12w, c2p21c, c2p21k12}, {c2p21k13w, c2p21c, c2p21k13}, {c2p21k14w, c2p21c, c2p21k14}};
// chip 2, words 190 to 192
void c2p22k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[190]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[191]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k0w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p22k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[190]) >> 15));
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[191]) >> 15));
  { const u32 x = (c.eramAt + c.address[183]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k1w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p22k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[190]) >> 15));
  c.eramData = c.eramWrite; const i32 v1 = wr(mul(m[498], c.coefficient[191]) >> 14);
  { const u32 x = (c.eramAt + c.address[183]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k2w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x121f2, 0};
void c2p22k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[190]) >> 15));
  c.eramData = c.eramWrite; const i32 v1 = wr(mul(m[498], c.coefficient[191]) >> 14);
  { const u32 x = (c.eramAt + c.address[183]) & mask; c.eramRead = e[x]; } const i32 s2 = m[499] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k3w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x121f2, 0x7f3};
void c2p22k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[190]) >> 15));
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[191]) >> 15));
  { const u32 x = (c.eramAt + c.address[183]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k4w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0};
void c2p22k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[190]) >> 15));
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[242], c.coefficient[191]) >> 15));
  { const u32 x = (c.eramAt + c.address[183]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k5w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x800f2, 0};
void c2p22k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[190]) >> 15));
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[191]) >> 15));
  { const u32 x = (c.eramAt + c.address[183]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k6w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x7f0, 0x80000, 0};
void c2p22k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[190]) >> 15));
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[191]) >> 15));
  { const u32 x = (c.eramAt + c.address[183]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k7w[] = {0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p22k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[181]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[190]) >> 15));
  const i32 v1 = wr(mul(m[498], c.coefficient[191]) >> 14);
  const i32 s2 = m[499] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k8w[] = {0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0x121f2, 0x7f3};
void c2p22k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[181]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[190]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(mul(m[498], c.coefficient[191]) >> 14);
  const i32 s2 = m[499] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k9w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x121f2, 0x7f3};
void c2p22k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[181]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[190]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(mul(m[256], c.coefficient[191]) >> 14);
  const i32 s2 = m[499] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k10w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x12100, 0x7f3};
void c2p22k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[181]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[190]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(mul(m[498], c.coefficient[191]) >> 14);
  const i32 s2 = m[499] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k11w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x121f2, 0x7f3};
void c2p22k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[181]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[190]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[191]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k12w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p22k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[181]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[190]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[191]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[256], c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k13w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0x700};
void c2p22k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[181]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[190]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[191]) >> 15));
  const i32 s2 = m[499] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k14w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0x7f3};
void c2p22k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[181]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[190]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(mul(m[498], c.coefficient[191]) >> 14);
  const i32 s2 = m[499] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k15w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0x121f2, 0x7f3};
void c2p22k16(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[181]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[190]) >> 15));
  c.eramData = c.eramWrite; const i32 v1 = wr(mul(m[498], c.coefficient[191]) >> 14);
  { const u32 x = (c.eramAt + c.address[183]) & mask; c.eramRead = e[x]; } const i32 s2 = m[499] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[192]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p22k16w[] = {0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x121f2, 0x7f3};
const i16 c2p22c[] = {0, 0, 0};
const u32 c2p22f[] = {0x7};
const CspKind c2p22[] = {{c2p22k0w, c2p22c, c2p22k0}, {c2p22k1w, c2p22c, c2p22k1}, {c2p22k2w, c2p22c, c2p22k2}, {c2p22k3w, c2p22c, c2p22k3}, {c2p22k4w, c2p22c, c2p22k4}, {c2p22k5w, c2p22c, c2p22k5}, {c2p22k6w, c2p22c, c2p22k6}, {c2p22k7w, c2p22c, c2p22k7}, {c2p22k8w, c2p22c, c2p22k8}, {c2p22k9w, c2p22c, c2p22k9}, {c2p22k10w, c2p22c, c2p22k10}, {c2p22k11w, c2p22c, c2p22k11}, {c2p22k12w, c2p22c, c2p22k12}, {c2p22k13w, c2p22c, c2p22k13}, {c2p22k14w, c2p22c, c2p22k14}, {c2p22k15w, c2p22c, c2p22k15}, {c2p22k16w, c2p22c, c2p22k16}};
// chip 2, words 193 to 195
void c2p23k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s2 = m[108] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[195]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p23k0w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c6c};
void c2p23k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[186]) & mask; c.eramRead = e[x]; } const i32 s2 = m[108] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[195]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p23k1w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0x2c6c};
void c2p23k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[186]) & mask; c.eramRead = e[x]; } const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(a0 + (mul(s2, c.coefficient[195]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p23k2w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
void c2p23k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[186]) & mask; c.eramRead = e[x]; } const i32 s2 = m[108] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[195]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p23k3w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x2c6c};
void c2p23k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[186]) & mask; c.eramRead = e[x]; } const i32 s2 = m[240] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[195]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p23k4w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x2cf0};
void c2p23k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[186]) & mask; c.eramRead = e[x]; } const i32 s2 = m[108] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[195]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p23k5w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0x2c6c};
void c2p23k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[186]) & mask; c.eramRead = e[x]; } const i32 s2 = m[108] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[195]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p23k6w[] = {0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c6c};
void c2p23k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(a0 + (mul(s2, c.coefficient[195]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p23k7w[] = {0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
void c2p23k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(a0 + (mul(s2, c.coefficient[195]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p23k8w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x7f0};
void c2p23k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 v2 = wr(a0 + (mul(m[364], c.coefficient[195]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p23k9w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x76c};
void c2p23k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(a0 + (mul(s2, c.coefficient[195]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p23k10w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x7f0};
void c2p23k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s2 = m[108] = sat(a0); const i32 v2 = wr(mul(s2, c.coefficient[195]) >> 15);
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p23k11w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x2c6c};
void c2p23k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(a0 + (mul(s2, c.coefficient[195]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p23k12w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
void c2p23k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[186]) & mask; c.eramRead = e[x]; } const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(a0 + (mul(s2, c.coefficient[195]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p23k13w[] = {0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
const i16 c2p23c[] = {0, 0, 0};
const u32 c2p23f[] = {0x4};
const CspKind c2p23[] = {{c2p23k0w, c2p23c, c2p23k0}, {c2p23k1w, c2p23c, c2p23k1}, {c2p23k2w, c2p23c, c2p23k2}, {c2p23k3w, c2p23c, c2p23k3}, {c2p23k4w, c2p23c, c2p23k4}, {c2p23k5w, c2p23c, c2p23k5}, {c2p23k6w, c2p23c, c2p23k6}, {c2p23k7w, c2p23c, c2p23k7}, {c2p23k8w, c2p23c, c2p23k8}, {c2p23k9w, c2p23c, c2p23k9}, {c2p23k10w, c2p23c, c2p23k10}, {c2p23k11w, c2p23c, c2p23k11}, {c2p23k12w, c2p23c, c2p23k12}, {c2p23k13w, c2p23c, c2p23k13}};
// chip 2, words 196 to 198
void c2p24k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[196]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[197]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[198]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p24k0w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p24k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[196]) >> 15));
  { const u32 x = (c.eramAt + c.address[188]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[197]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[198]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p24k1w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p24k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[499], c.coefficient[196]) >> 14));
  { const u32 x = (c.eramAt + c.address[188]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[197]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[198]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p24k2w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f3, 0, 0};
void c2p24k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[499], c.coefficient[196]) >> 14));
  { const u32 x = (c.eramAt + c.address[188]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[197]) >> 15);
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[198]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p24k3w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f3, 0x27f0, 0};
void c2p24k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[499], c.coefficient[196]) >> 14));
  { const u32 x = (c.eramAt + c.address[188]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[197]) >> 15);
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[100], c.coefficient[198]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p24k4w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f3, 0x27f0, 0x80064};
void c2p24k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[196]) >> 15));
  { const u32 x = (c.eramAt + c.address[188]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[197]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[198]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p24k5w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0};
void c2p24k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[196]) >> 15));
  { const u32 x = (c.eramAt + c.address[188]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[197]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[198]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p24k6w[] = {0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p24k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[499], c.coefficient[196]) >> 14));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[197]) >> 15);
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[100], c.coefficient[198]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p24k7w[] = {0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f3, 0x27f0, 0x80064};
void c2p24k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[256], c.coefficient[196]) >> 14));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[197]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[100], c.coefficient[198]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p24k8w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x10100, 0x27f0, 0x80064};
void c2p24k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[499], c.coefficient[196]) >> 14));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[197]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[100], c.coefficient[198]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p24k9w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x101f3, 0x27f0, 0x80064};
void c2p24k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[196]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[197]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[198]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p24k10w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p24k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[196]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[197]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[198]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p24k11w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000};
void c2p24k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[196]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[197]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[100], c.coefficient[198]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p24k12w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80064};
void c2p24k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[196]) >> 15));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[197]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[100], c.coefficient[198]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p24k13w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x27f0, 0x80064};
void c2p24k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[499], c.coefficient[196]) >> 14));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[197]) >> 15);
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[100], c.coefficient[198]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p24k14w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0x101f3, 0x27f0, 0x80064};
void c2p24k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[499], c.coefficient[196]) >> 14));
  { const u32 x = (c.eramAt + c.address[188]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(mul(s1, c.coefficient[197]) >> 15);
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[100], c.coefficient[198]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p24k15w[] = {0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f3, 0x27f0, 0x80064};
const i16 c2p24c[] = {0, 0, 0};
const u32 c2p24f[] = {0x7};
const CspKind c2p24[] = {{c2p24k0w, c2p24c, c2p24k0}, {c2p24k1w, c2p24c, c2p24k1}, {c2p24k2w, c2p24c, c2p24k2}, {c2p24k3w, c2p24c, c2p24k3}, {c2p24k4w, c2p24c, c2p24k4}, {c2p24k5w, c2p24c, c2p24k5}, {c2p24k6w, c2p24c, c2p24k6}, {c2p24k7w, c2p24c, c2p24k7}, {c2p24k8w, c2p24c, c2p24k8}, {c2p24k9w, c2p24c, c2p24k9}, {c2p24k10w, c2p24c, c2p24k10}, {c2p24k11w, c2p24c, c2p24k11}, {c2p24k12w, c2p24c, c2p24k12}, {c2p24k13w, c2p24c, c2p24k13}, {c2p24k14w, c2p24c, c2p24k14}, {c2p24k15w, c2p24c, c2p24k15}};
// chip 2, words 199 to 201
void c2p25k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[200]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k0w[] = {0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p25k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[200]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k1w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x7f0, 0x80000};
void c2p25k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[200]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k2w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x7f0, 0x80000};
void c2p25k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[200]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k3w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x6d, 0x7f0, 0x80000};
void c2p25k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[109] = sat(a2);
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[200]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k4w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc6d, 0x7f0, 0x80000};
void c2p25k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[109] = sat(a2);
  const i32 v1 = wr(mul(m[101], c.coefficient[200]) >> 14);
  c.eramData = c.eramWrite; const i32 s2 = m[99] = sat(a0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k5w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc6d, 0x12065, 0xc63};
void c2p25k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[109] = sat(a2);
  const i32 v1 = wr(mul(m[101], c.coefficient[200]) >> 14);
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k6w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc6d, 0x12065, 0x80000};
void c2p25k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[200]) >> 15));
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k7w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p25k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[109] = sat(a2);
  { const u32 x = (c.eramAt + c.address[191]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(mul(m[101], c.coefficient[200]) >> 14);
  const i32 s2 = m[99] = sat(a0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k8w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0xc6d, 0x12065, 0xc63};
void c2p25k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[191]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[200]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k9w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0};
void c2p25k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[191]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[200]) >> 15));
  c.tapLatch = c.tap; const i32 s2 = m[0] = sat(a0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k10w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0xc00};
void c2p25k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[191]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[200]) >> 15));
  c.tapLatch = c.tap; const i32 s2 = m[99] = sat(a0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k11w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0xc63};
void c2p25k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[191]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[200]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k12w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p25k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[191]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[200]) >> 14));
  c.tapLatch = c.tap; const i32 s2 = m[99] = sat(a0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k13w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x107f0, 0xc63};
void c2p25k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[191]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(mul(m[101], c.coefficient[200]) >> 14);
  c.tapLatch = c.tap; const i32 s2 = m[99] = sat(a0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k14w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x12065, 0xc63};
void c2p25k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[191]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(mul(m[240], c.coefficient[200]) >> 14);
  c.tapLatch = c.tap; const i32 s2 = m[99] = sat(a0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k15w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x120f0, 0xc63};
void c2p25k16(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[0] = sat(a2);
  { const u32 x = (c.eramAt + c.address[191]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(mul(m[101], c.coefficient[200]) >> 14);
  c.tapLatch = c.tap; const i32 s2 = m[99] = sat(a0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k16w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0xc00, 0x12065, 0xc63};
void c2p25k17(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[109] = sat(a2);
  { const u32 x = (c.eramAt + c.address[191]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(mul(m[101], c.coefficient[200]) >> 14);
  c.tapLatch = c.tap; const i32 s2 = m[99] = sat(a0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k17w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0xc6d, 0x12065, 0xc63};
void c2p25k18(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[109] = sat(a2);
  { const u32 x = (c.eramAt + c.address[191]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(mul(m[101], c.coefficient[200]) >> 14);
  c.tapLatch = c.tap; const i32 s2 = m[99] = sat(a0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k18w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0xc6d, 0x12065, 0xc63};
void c2p25k19(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[109] = sat(a2);
  { const u32 x = (c.eramAt + c.address[191]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(mul(m[101], c.coefficient[200]) >> 14);
  c.eramData = c.eramWrite; const i32 s2 = m[99] = sat(a0); const i32 v2 = wr(v1 + (mul(s2, c.coefficient[201]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p25k19w[] = {0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc6d, 0x12065, 0xc63};
const i16 c2p25c[] = {0, 0, 0};
const u32 c2p25f[] = {0x6};
const CspKind c2p25[] = {{c2p25k0w, c2p25c, c2p25k0}, {c2p25k1w, c2p25c, c2p25k1}, {c2p25k2w, c2p25c, c2p25k2}, {c2p25k3w, c2p25c, c2p25k3}, {c2p25k4w, c2p25c, c2p25k4}, {c2p25k5w, c2p25c, c2p25k5}, {c2p25k6w, c2p25c, c2p25k6}, {c2p25k7w, c2p25c, c2p25k7}, {c2p25k8w, c2p25c, c2p25k8}, {c2p25k9w, c2p25c, c2p25k9}, {c2p25k10w, c2p25c, c2p25k10}, {c2p25k11w, c2p25c, c2p25k11}, {c2p25k12w, c2p25c, c2p25k12}, {c2p25k13w, c2p25c, c2p25k13}, {c2p25k14w, c2p25c, c2p25k14}, {c2p25k15w, c2p25c, c2p25k15}, {c2p25k16w, c2p25c, c2p25k16}, {c2p25k17w, c2p25c, c2p25k17}, {c2p25k18w, c2p25c, c2p25k18}, {c2p25k19w, c2p25c, c2p25k19}};
// chip 2, words 202 to 205
void c2p26k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[497] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[202]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = m[110] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[205]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p26k0w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f1, 0x80000, 0, 0x2c6e};
void c2p26k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[497] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[202]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[196]) & mask; c.eramRead = e[x]; } const i32 s3 = m[110] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[205]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p26k1w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0x7f1, 0x80000, 0, 0x2c6e};
void c2p26k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[202]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[196]) & mask; c.eramRead = e[x]; } const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[205]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p26k2w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
void c2p26k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[202]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[196]) & mask; c.eramRead = e[x]; } const i32 s3 = m[110] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[205]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p26k3w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x2c6e};
void c2p26k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[202]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[196]) & mask; c.eramRead = e[x]; } const i32 s3 = m[240] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[205]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p26k4w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x2cf0};
void c2p26k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[202]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[196]) & mask; c.eramRead = e[x]; } const i32 s3 = m[110] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[205]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p26k5w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0x2c6e};
void c2p26k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[256], c.coefficient[202]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[196]) & mask; c.eramRead = e[x]; } const i32 s3 = m[110] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[205]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p26k6w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x700, 0x80000, 0, 0x2c6e};
void c2p26k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[497] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[202]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[196]) & mask; c.eramRead = e[x]; } const i32 s3 = m[110] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[205]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p26k7w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x7f1, 0x80000, 0, 0x2c6e};
void c2p26k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[497] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[202]) >> 15));
  c.tapLatch = c.tap;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[196]) & mask; c.eramRead = e[x]; } const i32 s3 = m[110] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[205]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p26k8w[] = {0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0x7f1, 0x80000, 0, 0x2c6e};
void c2p26k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[193]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[202]) >> 15));
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[205]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p26k9w[] = {0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
void c2p26k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[193]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[202]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[205]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p26k10w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x7f0};
void c2p26k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[193]) & mask; c.eramRead = e[x]; } const i32 s0 = m[497] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[202]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[205]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p26k11w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f1, 0, 0, 0x7f0};
void c2p26k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[193]) & mask; c.eramRead = e[x]; } const i32 s0 = m[497] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[202]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[205]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p26k12w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f1, 0x80000, 0, 0x7f0};
void c2p26k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[193]) & mask; c.eramRead = e[x]; } const i32 s0 = m[497] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[202]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = m[110] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[205]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p26k13w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f1, 0x80000, 0, 0x2c6e};
void c2p26k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[193]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[202]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[205]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p26k14w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
void c2p26k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[193]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[202]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[196]) & mask; c.eramRead = e[x]; } const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[205]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p26k15w[] = {0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
const i16 c2p26c[] = {0, 0, 0, 0};
const u32 c2p26f[] = {0x9};
const CspKind c2p26[] = {{c2p26k0w, c2p26c, c2p26k0}, {c2p26k1w, c2p26c, c2p26k1}, {c2p26k2w, c2p26c, c2p26k2}, {c2p26k3w, c2p26c, c2p26k3}, {c2p26k4w, c2p26c, c2p26k4}, {c2p26k5w, c2p26c, c2p26k5}, {c2p26k6w, c2p26c, c2p26k6}, {c2p26k7w, c2p26c, c2p26k7}, {c2p26k8w, c2p26c, c2p26k8}, {c2p26k9w, c2p26c, c2p26k9}, {c2p26k10w, c2p26c, c2p26k10}, {c2p26k11w, c2p26c, c2p26k11}, {c2p26k12w, c2p26c, c2p26k12}, {c2p26k13w, c2p26c, c2p26k13}, {c2p26k14w, c2p26c, c2p26k14}, {c2p26k15w, c2p26c, c2p26k15}};
// chip 2, words 206 to 208
void c2p27k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[206]) >> 15));
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k0w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p27k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[206]) >> 15));
  { const u32 x = (c.eramAt + c.address[198]) & mask; c.eramRead = e[x]; }
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k1w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p27k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[497], c.coefficient[206]) >> 14));
  { const u32 x = (c.eramAt + c.address[198]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k2w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f1, 0, 0};
void c2p27k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[497], c.coefficient[206]) >> 14));
  { const u32 x = (c.eramAt + c.address[198]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k3w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f1, 0xf2, 0};
void c2p27k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[497], c.coefficient[206]) >> 14));
  { const u32 x = (c.eramAt + c.address[198]) & mask; c.eramRead = e[x]; } const i32 s1 = m[498] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k4w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f1, 0x7f2, 0};
void c2p27k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[497], c.coefficient[206]) >> 14));
  { const u32 x = (c.eramAt + c.address[198]) & mask; c.eramRead = e[x]; } const i32 s1 = m[498] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k5w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f1, 0x7f2, 0x80000};
void c2p27k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[206]) >> 15));
  { const u32 x = (c.eramAt + c.address[198]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k6w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0};
void c2p27k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[497], c.coefficient[206]) >> 15));
  { const u32 x = (c.eramAt + c.address[198]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k7w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x801f1, 0, 0};
void c2p27k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[206]) >> 15));
  { const u32 x = (c.eramAt + c.address[198]) & mask; c.eramRead = e[x]; }
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k8w[] = {0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p27k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[497], c.coefficient[206]) >> 14));
  const i32 s1 = m[498] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k9w[] = {0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f1, 0x7f2, 0x80000};
void c2p27k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[497], c.coefficient[206]) >> 14));
  const i32 s1 = m[498] = c.eramRead;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k10w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x101f1, 0x7f2, 0x80000};
void c2p27k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[206]) >> 15));
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k11w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p27k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[206]) >> 15));
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k12w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000};
void c2p27k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[206]) >> 15));
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k13w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x700, 0x80000};
void c2p27k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[206]) >> 15));
  const i32 s1 = m[498] = c.eramRead;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k14w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x7f2, 0x80000};
void c2p27k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[497], c.coefficient[206]) >> 14));
  const i32 s1 = m[498] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k15w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0x101f1, 0x7f2, 0x80000};
void c2p27k16(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[497], c.coefficient[206]) >> 14));
  { const u32 x = (c.eramAt + c.address[198]) & mask; c.eramRead = e[x]; } const i32 s1 = m[498] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p27k16w[] = {0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f1, 0x7f2, 0x80000};
const i16 c2p27c[] = {0, 0, 0};
const u32 c2p27f[] = {0x1};
const CspKind c2p27[] = {{c2p27k0w, c2p27c, c2p27k0}, {c2p27k1w, c2p27c, c2p27k1}, {c2p27k2w, c2p27c, c2p27k2}, {c2p27k3w, c2p27c, c2p27k3}, {c2p27k4w, c2p27c, c2p27k4}, {c2p27k5w, c2p27c, c2p27k5}, {c2p27k6w, c2p27c, c2p27k6}, {c2p27k7w, c2p27c, c2p27k7}, {c2p27k8w, c2p27c, c2p27k8}, {c2p27k9w, c2p27c, c2p27k9}, {c2p27k10w, c2p27c, c2p27k10}, {c2p27k11w, c2p27c, c2p27k11}, {c2p27k12w, c2p27c, c2p27k12}, {c2p27k13w, c2p27c, c2p27k13}, {c2p27k14w, c2p27c, c2p27k14}, {c2p27k15w, c2p27c, c2p27k15}, {c2p27k16w, c2p27c, c2p27k16}};
// chip 2, words 209 to 211
void c2p28k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[210]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[211]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p28k0w[] = {0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p28k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[210]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[211]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p28k1w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x7f0, 0x80000};
void c2p28k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[210]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[211]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p28k2w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x7f0, 0x80000};
void c2p28k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[111] = sat(a2);
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[210]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(mul(m[498], c.coefficient[211]) >> 14);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p28k3w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc6f, 0, 0x121f2};
void c2p28k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[111] = sat(a2);
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[210]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[211]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p28k4w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc6f, 0, 0x80000};
void c2p28k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[111] = sat(a2);
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[210]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[211]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p28k5w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc6f, 0x7f0, 0x80000};
void c2p28k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[210]) >> 15));
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[211]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p28k6w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p28k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[111] = sat(a2);
  { const u32 x = (c.eramAt + c.address[201]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[210]) >> 15));
  const i32 v2 = wr(mul(m[498], c.coefficient[211]) >> 14);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p28k7w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0xc6f, 0, 0x121f2};
void c2p28k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[201]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[210]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(mul(m[498], c.coefficient[211]) >> 14);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p28k8w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x121f2};
void c2p28k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[201]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[210]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[211]) >> 14));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p28k9w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x10000};
void c2p28k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[201]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[210]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(mul(m[498], c.coefficient[211]) >> 14);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p28k10w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x121f2};
void c2p28k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[201]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[210]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[211]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p28k11w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p28k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[111] = sat(a2);
  { const u32 x = (c.eramAt + c.address[201]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[210]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(mul(m[498], c.coefficient[211]) >> 14);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p28k12w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0xc6f, 0, 0x121f2};
void c2p28k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[111] = sat(a2);
  { const u32 x = (c.eramAt + c.address[201]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[210]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(mul(m[498], c.coefficient[211]) >> 14);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p28k13w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0xc6f, 0, 0x121f2};
void c2p28k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[111] = sat(a2);
  { const u32 x = (c.eramAt + c.address[201]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[210]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(mul(m[498], c.coefficient[211]) >> 14);
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p28k14w[] = {0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc6f, 0, 0x121f2};
const i16 c2p28c[] = {0, 0, 0};
const u32 c2p28f[] = {0x6};
const CspKind c2p28[] = {{c2p28k0w, c2p28c, c2p28k0}, {c2p28k1w, c2p28c, c2p28k1}, {c2p28k2w, c2p28c, c2p28k2}, {c2p28k3w, c2p28c, c2p28k3}, {c2p28k4w, c2p28c, c2p28k4}, {c2p28k5w, c2p28c, c2p28k5}, {c2p28k6w, c2p28c, c2p28k6}, {c2p28k7w, c2p28c, c2p28k7}, {c2p28k8w, c2p28c, c2p28k8}, {c2p28k9w, c2p28c, c2p28k9}, {c2p28k10w, c2p28c, c2p28k10}, {c2p28k11w, c2p28c, c2p28k11}, {c2p28k12w, c2p28c, c2p28k12}, {c2p28k13w, c2p28c, c2p28k13}, {c2p28k14w, c2p28c, c2p28k14}};
// chip 2, words 212 to 215
void c2p29k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[212]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = m[112] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[215]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p29k0w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f3, 0x80000, 0, 0x2c70};
void c2p29k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[212]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[206]) & mask; c.eramRead = e[x]; } const i32 s3 = m[112] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[215]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p29k1w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0x7f3, 0x80000, 0, 0x2c70};
void c2p29k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[212]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[206]) & mask; c.eramRead = e[x]; } const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[215]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p29k2w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
void c2p29k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[212]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[206]) & mask; c.eramRead = e[x]; } const i32 s3 = m[112] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[215]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p29k3w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x2c70};
void c2p29k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[212]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[206]) & mask; c.eramRead = e[x]; } const i32 s3 = m[112] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[215]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p29k4w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0x2c70};
void c2p29k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[256], c.coefficient[212]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[206]) & mask; c.eramRead = e[x]; } const i32 s3 = m[112] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[215]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p29k5w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x700, 0x80000, 0, 0x2c70};
void c2p29k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[212]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[206]) & mask; c.eramRead = e[x]; } const i32 s3 = m[112] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[215]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p29k6w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x7f3, 0x80000, 0, 0x2c70};
void c2p29k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[212]) >> 15));
  c.tapLatch = c.tap;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[206]) & mask; c.eramRead = e[x]; } const i32 s3 = m[112] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[215]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p29k7w[] = {0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0x7f3, 0x80000, 0, 0x2c70};
void c2p29k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[203]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[212]) >> 15));
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[215]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p29k8w[] = {0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
void c2p29k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[203]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[212]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[215]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p29k9w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x7f0};
void c2p29k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[203]) & mask; c.eramRead = e[x]; } const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[212]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[215]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p29k10w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f3, 0, 0, 0x7f0};
void c2p29k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[203]) & mask; c.eramRead = e[x]; } const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[212]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[215]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p29k11w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f3, 0x80000, 0, 0x7f0};
void c2p29k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[203]) & mask; c.eramRead = e[x]; } const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[212]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = m[112] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[215]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p29k12w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f3, 0x80000, 0, 0x2c70};
void c2p29k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[203]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[212]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[215]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p29k13w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
void c2p29k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[203]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[212]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[206]) & mask; c.eramRead = e[x]; } const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[215]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p29k14w[] = {0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
const i16 c2p29c[] = {0, 0, 0, 0};
const u32 c2p29f[] = {0x9};
const CspKind c2p29[] = {{c2p29k0w, c2p29c, c2p29k0}, {c2p29k1w, c2p29c, c2p29k1}, {c2p29k2w, c2p29c, c2p29k2}, {c2p29k3w, c2p29c, c2p29k3}, {c2p29k4w, c2p29c, c2p29k4}, {c2p29k5w, c2p29c, c2p29k5}, {c2p29k6w, c2p29c, c2p29k6}, {c2p29k7w, c2p29c, c2p29k7}, {c2p29k8w, c2p29c, c2p29k8}, {c2p29k9w, c2p29c, c2p29k9}, {c2p29k10w, c2p29c, c2p29k10}, {c2p29k11w, c2p29c, c2p29k11}, {c2p29k12w, c2p29c, c2p29k12}, {c2p29k13w, c2p29c, c2p29k13}, {c2p29k14w, c2p29c, c2p29k14}};
// chip 2, words 216 to 218
void c2p30k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[216]) >> 15));
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p30k0w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p30k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[216]) >> 15));
  { const u32 x = (c.eramAt + c.address[208]) & mask; c.eramRead = e[x]; }
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p30k1w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p30k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[499], c.coefficient[216]) >> 14));
  { const u32 x = (c.eramAt + c.address[208]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p30k2w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f3, 0, 0};
void c2p30k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[499], c.coefficient[216]) >> 14));
  { const u32 x = (c.eramAt + c.address[208]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p30k3w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f3, 0x7f0, 0};
void c2p30k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[499], c.coefficient[216]) >> 14));
  { const u32 x = (c.eramAt + c.address[208]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p30k4w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f3, 0x7f0, 0x80000};
void c2p30k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[216]) >> 15));
  { const u32 x = (c.eramAt + c.address[208]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p30k5w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0};
void c2p30k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[216]) >> 15));
  { const u32 x = (c.eramAt + c.address[208]) & mask; c.eramRead = e[x]; }
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p30k6w[] = {0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p30k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[499], c.coefficient[216]) >> 14));
  const i32 s1 = m[496] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p30k7w[] = {0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f3, 0x7f0, 0x80000};
void c2p30k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[216]) >> 14));
  const i32 s1 = m[496] = c.eramRead;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p30k8w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x10000, 0x7f0, 0x80000};
void c2p30k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[256], c.coefficient[216]) >> 14));
  const i32 s1 = m[496] = c.eramRead;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p30k9w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x10100, 0x7f0, 0x80000};
void c2p30k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[499], c.coefficient[216]) >> 14));
  const i32 s1 = m[496] = c.eramRead;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p30k10w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x101f3, 0x7f0, 0x80000};
void c2p30k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[216]) >> 15));
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p30k11w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p30k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[216]) >> 15));
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p30k12w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000};
void c2p30k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[216]) >> 15));
  const i32 s1 = m[496] = c.eramRead;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p30k13w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x7f0, 0x80000};
void c2p30k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[499], c.coefficient[216]) >> 14));
  const i32 s1 = m[496] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p30k14w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0x101f3, 0x7f0, 0x80000};
void c2p30k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[499], c.coefficient[216]) >> 14));
  { const u32 x = (c.eramAt + c.address[208]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p30k15w[] = {0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x101f3, 0x7f0, 0x80000};
const i16 c2p30c[] = {0, 0, 0};
const u32 c2p30f[] = {0x1};
const CspKind c2p30[] = {{c2p30k0w, c2p30c, c2p30k0}, {c2p30k1w, c2p30c, c2p30k1}, {c2p30k2w, c2p30c, c2p30k2}, {c2p30k3w, c2p30c, c2p30k3}, {c2p30k4w, c2p30c, c2p30k4}, {c2p30k5w, c2p30c, c2p30k5}, {c2p30k6w, c2p30c, c2p30k6}, {c2p30k7w, c2p30c, c2p30k7}, {c2p30k8w, c2p30c, c2p30k8}, {c2p30k9w, c2p30c, c2p30k9}, {c2p30k10w, c2p30c, c2p30k10}, {c2p30k11w, c2p30c, c2p30k11}, {c2p30k12w, c2p30c, c2p30k12}, {c2p30k13w, c2p30c, c2p30k13}, {c2p30k14w, c2p30c, c2p30k14}, {c2p30k15w, c2p30c, c2p30k15}};
// chip 2, words 219 to 221
void c2p31k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[220]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p31k0w[] = {0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p31k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[220]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p31k1w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x7f0, 0x80000};
void c2p31k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[220]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p31k2w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x7f0, 0x80000};
void c2p31k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[113] = sat(a2);
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[220]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p31k3w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc71, 0, 0};
void c2p31k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[113] = sat(a2);
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[220]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p31k4w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc71, 0, 0x80000};
void c2p31k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[113] = sat(a2);
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[220]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p31k5w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc71, 0x7f0, 0x80000};
void c2p31k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[220]) >> 15));
  c.tapLatch = c.tap; c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p31k6w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p31k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[113] = sat(a2);
  { const u32 x = (c.eramAt + c.address[211]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[220]) >> 15));
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p31k7w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0xc71, 0, 0};
void c2p31k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[211]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[220]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p31k8w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0};
void c2p31k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[211]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[220]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p31k9w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0};
void c2p31k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[211]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[220]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p31k10w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p31k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[0] = sat(a2);
  { const u32 x = (c.eramAt + c.address[211]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[220]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p31k11w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0xc00, 0, 0};
void c2p31k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[113] = sat(a2);
  { const u32 x = (c.eramAt + c.address[211]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[220]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p31k12w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0xc71, 0, 0};
void c2p31k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[113] = sat(a2);
  { const u32 x = (c.eramAt + c.address[211]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[220]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p31k13w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0xc71, 0, 0};
void c2p31k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[113] = sat(a2);
  { const u32 x = (c.eramAt + c.address[211]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[220]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p31k14w[] = {0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xc71, 0, 0};
const i16 c2p31c[] = {0, 0, 0};
const u32 c2p31f[] = {0x2};
const CspKind c2p31[] = {{c2p31k0w, c2p31c, c2p31k0}, {c2p31k1w, c2p31c, c2p31k1}, {c2p31k2w, c2p31c, c2p31k2}, {c2p31k3w, c2p31c, c2p31k3}, {c2p31k4w, c2p31c, c2p31k4}, {c2p31k5w, c2p31c, c2p31k5}, {c2p31k6w, c2p31c, c2p31k6}, {c2p31k7w, c2p31c, c2p31k7}, {c2p31k8w, c2p31c, c2p31k8}, {c2p31k9w, c2p31c, c2p31k9}, {c2p31k10w, c2p31c, c2p31k10}, {c2p31k11w, c2p31c, c2p31k11}, {c2p31k12w, c2p31c, c2p31k12}, {c2p31k13w, c2p31c, c2p31k13}, {c2p31k14w, c2p31c, c2p31k14}};
// chip 2, words 222 to 225
void c2p32k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[497] = c.eramRead;
  c.tapLatch = c.tap;
  const i32 v3 = wr(a0 + (mul(m[0], c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k0w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f1, 0x80000, 0, 0};
void c2p32k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[497] = c.eramRead;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[216]) & mask; c.eramRead = e[x]; } const i32 v3 = wr(a0 + (mul(m[0], c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k1w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0x7f1, 0x80000, 0, 0};
void c2p32k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[216]) & mask; c.eramRead = e[x]; } const i32 v3 = wr(a0 + (mul(m[0], c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k2w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0};
void c2p32k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[216]) & mask; c.eramRead = e[x]; } const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(a0 + (mul(s3, c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k3w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
void c2p32k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[216]) & mask; c.eramRead = e[x]; } const i32 v3 = wr(a0 + (mul(m[0], c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k4w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0};
void c2p32k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[216]) & mask; c.eramRead = e[x]; } const i32 v3 = wr(a0 + (mul(m[0], c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k5w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x700, 0x80000, 0, 0};
void c2p32k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[497] = c.eramRead;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[216]) & mask; c.eramRead = e[x]; } const i32 v3 = wr(a0 + (mul(m[0], c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k6w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x7f1, 0x80000, 0, 0};
void c2p32k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[497] = c.eramRead;
  c.tapLatch = c.tap;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[216]) & mask; c.eramRead = e[x]; } const i32 v3 = wr(a0 + (mul(m[0], c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k7w[] = {0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0x7f1, 0x80000, 0, 0};
void c2p32k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[213]) & mask; c.eramRead = e[x]; }
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(a0 + (mul(s3, c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k8w[] = {0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
void c2p32k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[213]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(a0 + (mul(s3, c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k9w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x7f0};
void c2p32k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[213]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(a0 + (mul(s3, c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k10w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0xf1, 0, 0, 0x7f0};
void c2p32k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[213]) & mask; c.eramRead = e[x]; } const i32 s0 = m[497] = c.eramRead;
  c.tapLatch = c.tap;
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(a0 + (mul(s3, c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k11w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f1, 0, 0, 0x7f0};
void c2p32k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[213]) & mask; c.eramRead = e[x]; } const i32 s0 = m[497] = c.eramRead;
  c.tapLatch = c.tap;
  const i32 v3 = wr(a0 + (mul(m[0], c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k12w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f1, 0x80000, 0, 0};
void c2p32k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[213]) & mask; c.eramRead = e[x]; } const i32 s0 = m[497] = c.eramRead;
  c.tapLatch = c.tap;
  const i32 v3 = wr(a0 + (mul(m[256], c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k13w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f1, 0x80000, 0, 0x700};
void c2p32k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[213]) & mask; c.eramRead = e[x]; } const i32 s0 = m[497] = c.eramRead;
  c.tapLatch = c.tap;
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(a0 + (mul(s3, c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k14w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f1, 0x80000, 0, 0x7f0};
void c2p32k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[213]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(a0 + (mul(s3, c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k15w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
void c2p32k16(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[213]) & mask; c.eramRead = e[x]; }
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[216]) & mask; c.eramRead = e[x]; } const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(a0 + (mul(s3, c.coefficient[225]) >> 15));
  c.hist[0][0] = v3; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p32k16w[] = {0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
const i16 c2p32c[] = {0, 0, 0, 0};
const u32 c2p32f[] = {0x8};
const CspKind c2p32[] = {{c2p32k0w, c2p32c, c2p32k0}, {c2p32k1w, c2p32c, c2p32k1}, {c2p32k2w, c2p32c, c2p32k2}, {c2p32k3w, c2p32c, c2p32k3}, {c2p32k4w, c2p32c, c2p32k4}, {c2p32k5w, c2p32c, c2p32k5}, {c2p32k6w, c2p32c, c2p32k6}, {c2p32k7w, c2p32c, c2p32k7}, {c2p32k8w, c2p32c, c2p32k8}, {c2p32k9w, c2p32c, c2p32k9}, {c2p32k10w, c2p32c, c2p32k10}, {c2p32k11w, c2p32c, c2p32k11}, {c2p32k12w, c2p32c, c2p32k12}, {c2p32k13w, c2p32c, c2p32k13}, {c2p32k14w, c2p32c, c2p32k14}, {c2p32k15w, c2p32c, c2p32k15}, {c2p32k16w, c2p32c, c2p32k16}};
// chip 2, words 226 to 228
void c2p33k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p33k0w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p33k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[218]) & mask; c.eramRead = e[x]; }
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p33k1w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p33k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[218]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p33k2w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0};
void c2p33k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[218]) & mask; c.eramRead = e[x]; } const i32 s1 = m[498] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p33k3w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f2, 0};
void c2p33k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[218]) & mask; c.eramRead = e[x]; } const i32 s1 = m[498] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p33k4w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f2, 0x80000};
void c2p33k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[218]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p33k5w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0};
void c2p33k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[218]) & mask; c.eramRead = e[x]; }
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p33k6w[] = {0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p33k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[498] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p33k7w[] = {0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f2, 0x80000};
void c2p33k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s1 = m[498] = c.eramRead;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p33k8w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0x7f2, 0x80000};
void c2p33k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p33k9w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p33k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p33k10w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000};
void c2p33k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p33k11w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x700, 0x80000};
void c2p33k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s1 = m[498] = c.eramRead;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p33k12w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x7f2, 0x80000};
void c2p33k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s1 = m[498] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p33k13w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0x7f2, 0x80000};
void c2p33k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[218]) & mask; c.eramRead = e[x]; } const i32 s1 = m[498] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p33k14w[] = {0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f2, 0x80000};
const i16 c2p33c[] = {0, 0, 0};
const u32 c2p33f[] = {0x0};
const CspKind c2p33[] = {{c2p33k0w, c2p33c, c2p33k0}, {c2p33k1w, c2p33c, c2p33k1}, {c2p33k2w, c2p33c, c2p33k2}, {c2p33k3w, c2p33c, c2p33k3}, {c2p33k4w, c2p33c, c2p33k4}, {c2p33k5w, c2p33c, c2p33k5}, {c2p33k6w, c2p33c, c2p33k6}, {c2p33k7w, c2p33c, c2p33k7}, {c2p33k8w, c2p33c, c2p33k8}, {c2p33k9w, c2p33c, c2p33k9}, {c2p33k10w, c2p33c, c2p33k10}, {c2p33k11w, c2p33c, c2p33k11}, {c2p33k12w, c2p33c, c2p33k12}, {c2p33k13w, c2p33c, c2p33k13}, {c2p33k14w, c2p33c, c2p33k14}};
// chip 2, words 229 to 231
void c2p34k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[229]) >> 15));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[230]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[231]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p34k0w[] = {0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p34k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[229]) >> 15));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[230]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[231]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p34k1w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x7f0, 0x80000};
void c2p34k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[229]) >> 15));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[230]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[231]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p34k2w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x7f0, 0x80000};
void c2p34k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[496], c.coefficient[229]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[497], c.coefficient[230]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[498], c.coefficient[231]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p34k3w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x21f0, 0x1f1, 0x1f2};
void c2p34k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[496], c.coefficient[229]) >> 15);
  const i32 v1 = wr(v0 + (mul(m[497], c.coefficient[230]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[231]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p34k4w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x21f0, 0x1f1, 0x80000};
void c2p34k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[496], c.coefficient[229]) >> 15);
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[230]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[231]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p34k5w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x21f0, 0x7f0, 0x80000};
void c2p34k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[229]) >> 15));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[230]) >> 15));
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[231]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p34k6w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p34k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(mul(m[496], c.coefficient[229]) >> 15);
  { const u32 x = (c.eramAt + c.address[221]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[497], c.coefficient[230]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[498], c.coefficient[231]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p34k7w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0x21f0, 0x1f1, 0x1f2};
void c2p34k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[229]) >> 15));
  { const u32 x = (c.eramAt + c.address[221]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[496], c.coefficient[230]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[498], c.coefficient[231]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p34k8w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x1f0, 0x1f2};
void c2p34k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[229]) >> 15));
  { const u32 x = (c.eramAt + c.address[221]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[497], c.coefficient[230]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[498], c.coefficient[231]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p34k9w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x1f1, 0x1f2};
void c2p34k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[229]) >> 15));
  { const u32 x = (c.eramAt + c.address[221]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[230]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[231]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p34k10w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0};
void c2p34k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[229]) >> 15));
  { const u32 x = (c.eramAt + c.address[221]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[230]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[498], c.coefficient[231]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p34k11w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x1f2};
void c2p34k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[229]) >> 15));
  { const u32 x = (c.eramAt + c.address[221]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[230]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[231]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p34k12w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p34k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(mul(m[496], c.coefficient[229]) >> 15);
  { const u32 x = (c.eramAt + c.address[221]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[497], c.coefficient[230]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[498], c.coefficient[231]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p34k13w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x21f0, 0x1f1, 0x1f2};
void c2p34k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(mul(m[496], c.coefficient[229]) >> 15);
  { const u32 x = (c.eramAt + c.address[221]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[497], c.coefficient[230]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[498], c.coefficient[231]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p34k14w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0x21f0, 0x1f1, 0x1f2};
void c2p34k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(mul(m[496], c.coefficient[229]) >> 15);
  { const u32 x = (c.eramAt + c.address[221]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[497], c.coefficient[230]) >> 15));
  c.eramData = c.eramWrite; const i32 v2 = wr(v1 + (mul(m[498], c.coefficient[231]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p34k15w[] = {0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x21f0, 0x1f1, 0x1f2};
const i16 c2p34c[] = {0, 0, 0};
const u32 c2p34f[] = {0x7};
const CspKind c2p34[] = {{c2p34k0w, c2p34c, c2p34k0}, {c2p34k1w, c2p34c, c2p34k1}, {c2p34k2w, c2p34c, c2p34k2}, {c2p34k3w, c2p34c, c2p34k3}, {c2p34k4w, c2p34c, c2p34k4}, {c2p34k5w, c2p34c, c2p34k5}, {c2p34k6w, c2p34c, c2p34k6}, {c2p34k7w, c2p34c, c2p34k7}, {c2p34k8w, c2p34c, c2p34k8}, {c2p34k9w, c2p34c, c2p34k9}, {c2p34k10w, c2p34c, c2p34k10}, {c2p34k11w, c2p34c, c2p34k11}, {c2p34k12w, c2p34c, c2p34k12}, {c2p34k13w, c2p34c, c2p34k13}, {c2p34k14w, c2p34c, c2p34k14}, {c2p34k15w, c2p34c, c2p34k15}};
// chip 2, words 232 to 235
void c2p35k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[232]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[233]) >> 15));
  const i32 s3 = m[81] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[235]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p35k0w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f3, 0x80000, 0, 0x2c51};
void c2p35k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[232]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[233]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[226]) & mask; c.eramRead = e[x]; } const i32 s3 = m[81] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[235]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p35k1w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0x7f3, 0x80000, 0, 0x2c51};
void c2p35k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[232]) >> 15));
  const i32 s1 = m[81] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[233]) >> 15);
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[226]) & mask; c.eramRead = e[x]; } const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(mul(s3, c.coefficient[235]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p35k2w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x3c51, 0, 0x27f0};
void c2p35k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[232]) >> 15));
  const i32 s1 = m[81] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[233]) >> 15);
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[226]) & mask; c.eramRead = e[x]; } const i32 s3 = m[81] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[235]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p35k3w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x3c51, 0, 0x2c51};
void c2p35k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[232]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[233]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[226]) & mask; c.eramRead = e[x]; } const i32 s3 = m[81] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[235]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p35k4w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0x2c51};
void c2p35k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[232]) >> 15));
  const i32 s1 = m[81] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[233]) >> 15);
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[226]) & mask; c.eramRead = e[x]; } const i32 s3 = m[81] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[235]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p35k5w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x83c51, 0, 0x2c51};
void c2p35k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[232]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[233]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[226]) & mask; c.eramRead = e[x]; } const i32 s3 = m[81] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[235]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p35k6w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x7f3, 0x80000, 0, 0x2c51};
void c2p35k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[232]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[233]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[226]) & mask; c.eramRead = e[x]; } const i32 s3 = m[81] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[235]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p35k7w[] = {0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0x7f3, 0x80000, 0, 0x2c51};
void c2p35k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[223]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[232]) >> 15));
  const i32 s1 = m[81] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[233]) >> 15);
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(mul(s3, c.coefficient[235]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p35k8w[] = {0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0x3c51, 0, 0x27f0};
void c2p35k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[223]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[232]) >> 15));
  c.tapLatch = c.tap; const i32 s1 = m[81] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[233]) >> 15);
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(mul(s3, c.coefficient[235]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p35k9w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x3c51, 0, 0x27f0};
void c2p35k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[223]) & mask; c.eramRead = e[x]; } const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[232]) >> 15));
  c.tapLatch = c.tap; const i32 s1 = m[81] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[233]) >> 15);
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(mul(s3, c.coefficient[235]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p35k10w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f3, 0x3c51, 0, 0x27f0};
void c2p35k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[223]) & mask; c.eramRead = e[x]; } const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[232]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[233]) >> 15));
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(mul(s3, c.coefficient[235]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p35k11w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f3, 0x80000, 0, 0x27f0};
void c2p35k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[223]) & mask; c.eramRead = e[x]; } const i32 s0 = m[499] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[232]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[233]) >> 15));
  const i32 s3 = m[81] = sat(v0); const i32 v3 = wr(mul(s3, c.coefficient[235]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p35k12w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f3, 0x80000, 0, 0x2c51};
void c2p35k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[223]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[232]) >> 15));
  c.tapLatch = c.tap; const i32 s1 = m[81] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[233]) >> 15);
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(mul(s3, c.coefficient[235]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p35k13w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0x3c51, 0, 0x27f0};
void c2p35k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[223]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[232]) >> 15));
  const i32 s1 = m[81] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[233]) >> 15);
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[226]) & mask; c.eramRead = e[x]; } const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(mul(s3, c.coefficient[235]) >> 15);
  c.hist[0][0] = v3; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p35k14w[] = {0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x3c51, 0, 0x27f0};
const i16 c2p35c[] = {0, 0, 0, 0};
const u32 c2p35f[] = {0xb};
const CspKind c2p35[] = {{c2p35k0w, c2p35c, c2p35k0}, {c2p35k1w, c2p35c, c2p35k1}, {c2p35k2w, c2p35c, c2p35k2}, {c2p35k3w, c2p35c, c2p35k3}, {c2p35k4w, c2p35c, c2p35k4}, {c2p35k5w, c2p35c, c2p35k5}, {c2p35k6w, c2p35c, c2p35k6}, {c2p35k7w, c2p35c, c2p35k7}, {c2p35k8w, c2p35c, c2p35k8}, {c2p35k9w, c2p35c, c2p35k9}, {c2p35k10w, c2p35c, c2p35k10}, {c2p35k11w, c2p35c, c2p35k11}, {c2p35k12w, c2p35c, c2p35k12}, {c2p35k13w, c2p35c, c2p35k13}, {c2p35k14w, c2p35c, c2p35k14}};
// chip 2, words 236 to 239
void c2p36k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s1 = m[81] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(237)) >> 15);
  c.eramData = c.eramWrite;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p36k0w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xde51, 0, 0};
void c2p36k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[228]) & mask; c.eramRead = e[x]; } const i32 s1 = m[81] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(237)) >> 15);
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p36k1w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0xde51, 0, 0};
void c2p36k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[228]) & mask; c.eramRead = e[x]; } const i32 s1 = m[500] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[237]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p36k2w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f4, 0, 0};
void c2p36k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[228]) & mask; c.eramRead = e[x]; } const i32 s1 = m[500] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[237]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p36k3w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f4, 0x80000, 0};
void c2p36k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[228]) & mask; c.eramRead = e[x]; } const i32 s1 = m[81] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(237)) >> 15);
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p36k4w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0xde51, 0, 0};
void c2p36k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[228]) & mask; c.eramRead = e[x]; } const i32 s1 = m[81] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(237)) >> 15);
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p36k5w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0xde51, 0, 0};
void c2p36k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[228]) & mask; c.eramRead = e[x]; } const i32 s1 = m[81] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(237)) >> 15);
  c.eramData = c.eramWrite;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p36k6w[] = {0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xde51, 0, 0};
void c2p36k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[500] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[237]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p36k7w[] = {0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f4, 0x80000, 0};
void c2p36k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s1 = m[500] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[237]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p36k8w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0x7f4, 0x80000, 0};
void c2p36k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s1 = m[500] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[237]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p36k9w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x7f4, 0x80000, 0};
void c2p36k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s1 = m[81] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(237)) >> 15);
  c.eramData = c.eramWrite;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p36k10w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xde51, 0, 0};
void c2p36k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s1 = m[81] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(237)) >> 15);
  c.eramData = c.eramWrite;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p36k11w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0xde51, 0x80000, 0};
void c2p36k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s1 = m[500] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[237]) >> 15));
  c.tapLatch = c.tap;
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p36k12w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0x7f4, 0x80000, 0};
void c2p36k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[228]) & mask; c.eramRead = e[x]; } const i32 s1 = m[500] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[237]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p36k13w[] = {0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f4, 0x80000, 0};
const i16 c2p36c[] = {0, 0, 0, 0};
const u32 c2p36f[] = {0x2};
const CspKind c2p36[] = {{c2p36k0w, c2p36c, c2p36k0}, {c2p36k1w, c2p36c, c2p36k1}, {c2p36k2w, c2p36c, c2p36k2}, {c2p36k3w, c2p36c, c2p36k3}, {c2p36k4w, c2p36c, c2p36k4}, {c2p36k5w, c2p36c, c2p36k5}, {c2p36k6w, c2p36c, c2p36k6}, {c2p36k7w, c2p36c, c2p36k7}, {c2p36k8w, c2p36c, c2p36k8}, {c2p36k9w, c2p36c, c2p36k9}, {c2p36k10w, c2p36c, c2p36k10}, {c2p36k11w, c2p36c, c2p36k11}, {c2p36k12w, c2p36c, c2p36k12}, {c2p36k13w, c2p36c, c2p36k13}};
// chip 2, words 240 to 242
void c2p37k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[240]) >> 15));
  c.tapLatch = c.tap; const i32 s1 = m[81] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(241)) >> 15);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = b0;
}
const u32 c2p37k0w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x8de51, 0};
void c2p37k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[240]) >> 15));
  c.eramData = c.eramWrite; const i32 s1 = m[81] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(241)) >> 15);
  { const u32 x = (c.eramAt + c.address[233]) & mask; c.eramRead = e[x]; }
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = b0;
}
const u32 c2p37k1w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x7f0, 0x8de51, 0};
void c2p37k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[240]) >> 15));
  c.eramData = c.eramWrite; const i32 s1 = m[81] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(241)) >> 15);
  { const u32 x = (c.eramAt + c.address[233]) & mask; c.eramRead = e[x]; }
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = b0;
}
const u32 c2p37k2w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x7f0, 0x8de51, 0};
void c2p37k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[81] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(240)) >> 15);
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[241]) >> 15));
  { const u32 x = (c.eramAt + c.address[233]) & mask; c.eramRead = e[x]; }
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p37k3w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0xcc51, 0, 0};
void c2p37k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[81] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(240)) >> 15);
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[241]) >> 15));
  { const u32 x = (c.eramAt + c.address[233]) & mask; c.eramRead = e[x]; } const i32 s2 = m[496] = c.eramRead;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p37k4w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0xcc51, 0, 0x7f0};
void c2p37k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[81] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(240)) >> 15);
  c.eramData = c.eramWrite; const i32 s1 = m[81] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(241)) >> 15);
  { const u32 x = (c.eramAt + c.address[233]) & mask; c.eramRead = e[x]; }
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = b0;
}
const u32 c2p37k5w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0xcc51, 0x8de51, 0};
void c2p37k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[240]) >> 15));
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 s1 = m[81] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(241)) >> 15);
  { const u32 x = (c.eramAt + c.address[233]) & mask; c.eramRead = e[x]; }
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = b0;
}
const u32 c2p37k6w[] = {0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x8de51, 0};
void c2p37k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[231]) & mask; c.eramRead = e[x]; } const i32 s0 = m[81] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(240)) >> 15);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[241]) >> 15));
  const i32 s2 = m[496] = c.eramRead;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p37k7w[] = {0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0xcc51, 0, 0x7f0};
void c2p37k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[231]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[240]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[241]) >> 15));
  const i32 s2 = m[496] = c.eramRead;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p37k8w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0, 0x7f0};
void c2p37k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[231]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[240]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[81], c.coefficient[241]) >> 15));
  const i32 s2 = m[496] = c.eramRead;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p37k9w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x51, 0x7f0};
void c2p37k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[231]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[240]) >> 15));
  c.tapLatch = c.tap; const i32 s1 = m[81] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(241)) >> 15);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = b0;
}
const u32 c2p37k10w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x8de51, 0};
void c2p37k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[231]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[240]) >> 15));
  c.tapLatch = c.tap; const i32 s1 = m[81] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(241)) >> 15);
  const i32 s2 = m[496] = c.eramRead;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = b0;
}
const u32 c2p37k11w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x8de51, 0x7f0};
void c2p37k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[231]) & mask; c.eramRead = e[x]; } const i32 s0 = m[81] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(240)) >> 15);
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[241]) >> 15));
  const i32 s2 = m[496] = c.eramRead;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p37k12w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0xcc51, 0, 0x7f0};
void c2p37k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[231]) & mask; c.eramRead = e[x]; } const i32 s0 = m[240] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(240)) >> 15);
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[241]) >> 15));
  const i32 s2 = m[496] = c.eramRead;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p37k13w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0xccf0, 0, 0x7f0};
void c2p37k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[231]) & mask; c.eramRead = e[x]; } const i32 s0 = m[81] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(240)) >> 15);
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[241]) >> 15));
  const i32 s2 = m[496] = c.eramRead;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p37k14w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0xcc51, 0, 0x7f0};
void c2p37k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[231]) & mask; c.eramRead = e[x]; } const i32 s0 = m[81] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(240)) >> 15);
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[241]) >> 15));
  { const u32 x = (c.eramAt + c.address[233]) & mask; c.eramRead = e[x]; } const i32 s2 = m[496] = c.eramRead;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p37k15w[] = {0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0xcc51, 0, 0x7f0};
const i16 c2p37c[] = {0, 0, 0};
const u32 c2p37f[] = {0x3};
const CspKind c2p37[] = {{c2p37k0w, c2p37c, c2p37k0}, {c2p37k1w, c2p37c, c2p37k1}, {c2p37k2w, c2p37c, c2p37k2}, {c2p37k3w, c2p37c, c2p37k3}, {c2p37k4w, c2p37c, c2p37k4}, {c2p37k5w, c2p37c, c2p37k5}, {c2p37k6w, c2p37c, c2p37k6}, {c2p37k7w, c2p37c, c2p37k7}, {c2p37k8w, c2p37c, c2p37k8}, {c2p37k9w, c2p37c, c2p37k9}, {c2p37k10w, c2p37c, c2p37k10}, {c2p37k11w, c2p37c, c2p37k11}, {c2p37k12w, c2p37c, c2p37k12}, {c2p37k13w, c2p37c, c2p37k13}, {c2p37k14w, c2p37c, c2p37k14}, {c2p37k15w, c2p37c, c2p37k15}};
// chip 2, words 243 to 245
void c2p38k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s0 = m[81] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(243)) >> 15);
  const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k0w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x8cc51, 0, 0};
void c2p38k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[81] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(243)) >> 15);
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[236]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k1w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x8cc51, 0, 0};
void c2p38k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[243]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[236]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k2w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0};
void c2p38k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[243]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[236]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k3w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x51, 0};
void c2p38k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[243]) >> 15));
  c.eramData = c.eramWrite; const i32 s1 = m[81] = sat(b1);
  { const u32 x = (c.eramAt + c.address[236]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k4w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0xe51, 0};
void c2p38k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[243]) >> 15));
  c.eramData = c.eramWrite; const i32 s1 = m[81] = sat(b1);
  { const u32 x = (c.eramAt + c.address[236]) & mask; c.eramRead = e[x]; } const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v0 + (mul(s2, c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k5w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0xe51, 0x7f0};
void c2p38k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[81] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(243)) >> 15);
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[236]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k6w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x8cc51, 0, 0};
void c2p38k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s0 = m[81] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(243)) >> 15);
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[236]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k7w[] = {0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x8cc51, 0, 0};
void c2p38k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[243]) >> 15));
  const i32 s1 = m[81] = sat(b1);
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v0 + (mul(s2, c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k8w[] = {0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0xe51, 0x7f0};
void c2p38k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[243]) >> 15));
  const i32 s1 = m[81] = sat(b1);
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v0 + (mul(s2, c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k9w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0xe51, 0x7f0};
void c2p38k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s0 = m[81] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(243)) >> 15);
  const i32 s1 = m[81] = sat(b1);
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v0 + (mul(s2, c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k10w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0xcc51, 0xe51, 0x7f0};
void c2p38k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s0 = m[81] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(243)) >> 15);
  const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k11w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x8cc51, 0, 0};
void c2p38k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s0 = m[81] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(243)) >> 15);
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v0 + (mul(s2, c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k12w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x8cc51, 0, 0x7f0};
void c2p38k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s0 = m[81] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(243)) >> 15);
  const i32 s1 = m[0] = sat(b1);
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v0 + (mul(s2, c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k13w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x8cc51, 0xe00, 0x7f0};
void c2p38k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s0 = m[81] = sat(a2); const i32 v0 = wr(mul(s0, c.factor(243)) >> 15);
  const i32 s1 = m[81] = sat(b1);
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v0 + (mul(s2, c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k14w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x8cc51, 0xe51, 0x7f0};
void c2p38k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[243]) >> 15));
  const i32 s1 = m[81] = sat(b1);
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v0 + (mul(s2, c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k15w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0xe51, 0x7f0};
void c2p38k16(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[243]) >> 15));
  c.eramData = c.eramWrite; const i32 s1 = m[81] = sat(b1);
  { const u32 x = (c.eramAt + c.address[236]) & mask; c.eramRead = e[x]; } const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v0 + (mul(s2, c.coefficient[245]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p38k16w[] = {0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0xe51, 0x7f0};
const i16 c2p38c[] = {0, 0, 0};
const u32 c2p38f[] = {0x5};
const CspKind c2p38[] = {{c2p38k0w, c2p38c, c2p38k0}, {c2p38k1w, c2p38c, c2p38k1}, {c2p38k2w, c2p38c, c2p38k2}, {c2p38k3w, c2p38c, c2p38k3}, {c2p38k4w, c2p38c, c2p38k4}, {c2p38k5w, c2p38c, c2p38k5}, {c2p38k6w, c2p38c, c2p38k6}, {c2p38k7w, c2p38c, c2p38k7}, {c2p38k8w, c2p38c, c2p38k8}, {c2p38k9w, c2p38c, c2p38k9}, {c2p38k10w, c2p38c, c2p38k10}, {c2p38k11w, c2p38c, c2p38k11}, {c2p38k12w, c2p38c, c2p38k12}, {c2p38k13w, c2p38c, c2p38k13}, {c2p38k14w, c2p38c, c2p38k14}, {c2p38k15w, c2p38c, c2p38k15}, {c2p38k16w, c2p38c, c2p38k16}};
// chip 2, words 246 to 248
void c2p39k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p39k0w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p39k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[238]) & mask; c.eramRead = e[x]; }
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p39k1w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p39k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[81] = sat(a2);
  { const u32 x = (c.eramAt + c.address[238]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p39k2w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0xc51, 0, 0};
void c2p39k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[81] = sat(a2);
  { const u32 x = (c.eramAt + c.address[238]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p39k3w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0xc51, 0xf1, 0};
void c2p39k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[81] = sat(a2);
  { const u32 x = (c.eramAt + c.address[238]) & mask; c.eramRead = e[x]; } const i32 s1 = m[497] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p39k4w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0xc51, 0x7f1, 0};
void c2p39k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[81] = sat(a2);
  { const u32 x = (c.eramAt + c.address[238]) & mask; c.eramRead = e[x]; } const i32 s1 = m[497] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p39k5w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0xc51, 0x7f1, 0x80000};
void c2p39k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[238]) & mask; c.eramRead = e[x]; }
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p39k6w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0};
void c2p39k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[238]) & mask; c.eramRead = e[x]; }
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p39k7w[] = {0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p39k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[81] = sat(a2);
  const i32 s1 = m[497] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p39k8w[] = {0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0xc51, 0x7f1, 0x80000};
void c2p39k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s0 = m[81] = sat(a2);
  const i32 s1 = m[497] = c.eramRead;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p39k9w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0xc51, 0x7f1, 0x80000};
void c2p39k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p39k10w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0};
void c2p39k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p39k11w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000};
void c2p39k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p39k12w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x700, 0x80000};
void c2p39k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s1 = m[497] = c.eramRead;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p39k13w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x7f1, 0x80000};
void c2p39k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s0 = m[81] = sat(a2);
  const i32 s1 = m[497] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p39k14w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0xc51, 0x7f1, 0x80000};
void c2p39k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = m[81] = sat(a2);
  { const u32 x = (c.eramAt + c.address[238]) & mask; c.eramRead = e[x]; } const i32 s1 = m[497] = c.eramRead;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p39k15w[] = {0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0xc51, 0x7f1, 0x80000};
const i16 c2p39c[] = {0, 0, 0};
const u32 c2p39f[] = {0x0};
const CspKind c2p39[] = {{c2p39k0w, c2p39c, c2p39k0}, {c2p39k1w, c2p39c, c2p39k1}, {c2p39k2w, c2p39c, c2p39k2}, {c2p39k3w, c2p39c, c2p39k3}, {c2p39k4w, c2p39c, c2p39k4}, {c2p39k5w, c2p39c, c2p39k5}, {c2p39k6w, c2p39c, c2p39k6}, {c2p39k7w, c2p39c, c2p39k7}, {c2p39k8w, c2p39c, c2p39k8}, {c2p39k9w, c2p39c, c2p39k9}, {c2p39k10w, c2p39c, c2p39k10}, {c2p39k11w, c2p39c, c2p39k11}, {c2p39k12w, c2p39c, c2p39k12}, {c2p39k13w, c2p39c, c2p39k13}, {c2p39k14w, c2p39c, c2p39k14}, {c2p39k15w, c2p39c, c2p39k15}};
// chip 2, words 249 to 252
void c2p40k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[250]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p40k0w[] = {0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p40k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[250]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[243]) & mask; c.eramRead = e[x]; }
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p40k1w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p40k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[250]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[243]) & mask; c.eramRead = e[x]; }
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p40k2w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0};
void c2p40k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[250]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[243]) & mask; c.eramRead = e[x]; } const i32 s3 = m[498] = c.eramRead;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p40k3w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f2};
void c2p40k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[250]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[243]) & mask; c.eramRead = e[x]; }
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p40k4w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0};
void c2p40k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[250]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[243]) & mask; c.eramRead = e[x]; }
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p40k5w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x7f0, 0x80000, 0};
void c2p40k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[250]) >> 15));
  c.tapLatch = c.tap; c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[243]) & mask; c.eramRead = e[x]; }
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p40k6w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p40k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[241]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[250]) >> 15));
  const i32 s3 = m[498] = c.eramRead;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p40k7w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f2};
void c2p40k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[241]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[250]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = m[498] = c.eramRead;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p40k8w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0x7f2};
void c2p40k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[241]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[250]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = m[498] = c.eramRead;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p40k9w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0, 0x7f2};
void c2p40k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[241]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[250]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p40k10w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p40k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[241]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[250]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = m[498] = c.eramRead;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p40k11w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0x7f2};
void c2p40k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[241]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[250]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = m[498] = c.eramRead;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p40k12w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0x7f2};
void c2p40k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[241]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[250]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[243]) & mask; c.eramRead = e[x]; } const i32 s3 = m[498] = c.eramRead;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p40k13w[] = {0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f2};
const i16 c2p40c[] = {0, 0, 0, 0};
const u32 c2p40f[] = {0x2};
const CspKind c2p40[] = {{c2p40k0w, c2p40c, c2p40k0}, {c2p40k1w, c2p40c, c2p40k1}, {c2p40k2w, c2p40c, c2p40k2}, {c2p40k3w, c2p40c, c2p40k3}, {c2p40k4w, c2p40c, c2p40k4}, {c2p40k5w, c2p40c, c2p40k5}, {c2p40k6w, c2p40c, c2p40k6}, {c2p40k7w, c2p40c, c2p40k7}, {c2p40k8w, c2p40c, c2p40k8}, {c2p40k9w, c2p40c, c2p40k9}, {c2p40k10w, c2p40c, c2p40k10}, {c2p40k11w, c2p40c, c2p40k11}, {c2p40k12w, c2p40c, c2p40k12}, {c2p40k13w, c2p40c, c2p40k13}};
// chip 2, words 253 to 255
void c2p41k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 v1 = wr(mul(m[496], c.coefficient[254]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[497], c.coefficient[255]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p41k0w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x21f0, 0x1f1};
void c2p41k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v1 = wr(mul(m[496], c.coefficient[254]) >> 15);
  { const u32 x = (c.eramAt + c.address[246]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[497], c.coefficient[255]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p41k1w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0x21f0, 0x1f1};
void c2p41k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[254]) >> 15));
  { const u32 x = (c.eramAt + c.address[246]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[497], c.coefficient[255]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p41k2w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x1f1};
void c2p41k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[254]) >> 15));
  { const u32 x = (c.eramAt + c.address[246]) & mask; c.eramRead = e[x]; } const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[255]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p41k3w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
void c2p41k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v1 = wr(mul(m[496], c.coefficient[254]) >> 15);
  { const u32 x = (c.eramAt + c.address[246]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[497], c.coefficient[255]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p41k4w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x21f0, 0x1f1};
void c2p41k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v1 = wr(mul(m[496], c.coefficient[254]) >> 15);
  { const u32 x = (c.eramAt + c.address[246]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[497], c.coefficient[255]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p41k5w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0x21f0, 0x1f1};
void c2p41k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  c.eramData = c.eramWrite; const i32 v1 = wr(mul(m[496], c.coefficient[254]) >> 15);
  { const u32 x = (c.eramAt + c.address[246]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[497], c.coefficient[255]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p41k6w[] = {0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x21f0, 0x1f1};
void c2p41k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[254]) >> 15));
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[255]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p41k7w[] = {0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
void c2p41k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[254]) >> 15));
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[255]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p41k8w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x7f0};
void c2p41k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[254]) >> 15));
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[255]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p41k9w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x7f0};
void c2p41k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 v1 = wr(mul(m[496], c.coefficient[254]) >> 15);
  const i32 v2 = wr(v1 + (mul(m[497], c.coefficient[255]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p41k10w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x21f0, 0x1f1};
void c2p41k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 v1 = wr(mul(m[496], c.coefficient[254]) >> 15);
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[255]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p41k11w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x21f0, 0x7f0};
void c2p41k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 v1 = wr(mul(m[496], c.coefficient[254]) >> 15);
  const i32 s2 = m[497] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[255]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p41k12w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x21f0, 0x7f1};
void c2p41k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[254]) >> 15));
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[255]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p41k13w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
void c2p41k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[254]) >> 15));
  { const u32 x = (c.eramAt + c.address[246]) & mask; c.eramRead = e[x]; } const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[255]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p41k14w[] = {0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0};
const i16 c2p41c[] = {0, 0, 0};
const u32 c2p41f[] = {0x6};
const CspKind c2p41[] = {{c2p41k0w, c2p41c, c2p41k0}, {c2p41k1w, c2p41c, c2p41k1}, {c2p41k2w, c2p41c, c2p41k2}, {c2p41k3w, c2p41c, c2p41k3}, {c2p41k4w, c2p41c, c2p41k4}, {c2p41k5w, c2p41c, c2p41k5}, {c2p41k6w, c2p41c, c2p41k6}, {c2p41k7w, c2p41c, c2p41k7}, {c2p41k8w, c2p41c, c2p41k8}, {c2p41k9w, c2p41c, c2p41k9}, {c2p41k10w, c2p41c, c2p41k10}, {c2p41k11w, c2p41c, c2p41k11}, {c2p41k12w, c2p41c, c2p41k12}, {c2p41k13w, c2p41c, c2p41k13}, {c2p41k14w, c2p41c, c2p41k14}};
// chip 2, words 256 to 259
void c2p42k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[256]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[257]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p42k0w[] = {0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0};
void c2p42k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[256]) >> 15));
  { const u32 x = (c.eramAt + c.address[248]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[257]) >> 15));
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p42k1w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0};
void c2p42k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[498], c.coefficient[256]) >> 15));
  { const u32 x = (c.eramAt + c.address[248]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[257]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p42k2w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x1f2, 0, 0, 0};
void c2p42k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[498], c.coefficient[256]) >> 15));
  { const u32 x = (c.eramAt + c.address[248]) & mask; c.eramRead = e[x]; } const i32 s1 = m[499] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[257]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p42k3w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x1f2, 0x7f3, 0, 0};
void c2p42k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[256]) >> 15));
  { const u32 x = (c.eramAt + c.address[248]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[257]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p42k4w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0};
void c2p42k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[256]) >> 15));
  { const u32 x = (c.eramAt + c.address[248]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[257]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p42k5w[] = {0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0};
void c2p42k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[498], c.coefficient[256]) >> 15));
  const i32 s1 = m[499] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[257]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p42k6w[] = {0x80000, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0x1f2, 0x7f3, 0, 0};
void c2p42k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[256], c.coefficient[256]) >> 15));
  const i32 s1 = m[499] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[257]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p42k7w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x100, 0x7f3, 0, 0};
void c2p42k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[498], c.coefficient[256]) >> 15));
  const i32 s1 = m[499] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[257]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p42k8w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x1f2, 0x7f3, 0, 0};
void c2p42k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[256]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[257]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p42k9w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0};
void c2p42k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[256]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[256], c.coefficient[257]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p42k10w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x700, 0, 0};
void c2p42k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[256]) >> 15));
  const i32 s1 = m[499] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[257]) >> 15));
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p42k11w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x7f3, 0, 0};
void c2p42k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[498], c.coefficient[256]) >> 15));
  const i32 s1 = m[499] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[257]) >> 15));
  c.tapLatch = c.tap;
  c.eramData = c.eramWrite;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p42k12w[] = {0x80000, 0, 0, 0, 0, 0x80000, 0, 0x80000, 0, 0, 0x1f2, 0x7f3, 0, 0};
void c2p42k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[498], c.coefficient[256]) >> 15));
  { const u32 x = (c.eramAt + c.address[248]) & mask; c.eramRead = e[x]; } const i32 s1 = m[499] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[257]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p42k13w[] = {0x80000, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x1f2, 0x7f3, 0, 0};
const i16 c2p42c[] = {0, 0, 0, 0};
const u32 c2p42f[] = {0x3};
const CspKind c2p42[] = {{c2p42k0w, c2p42c, c2p42k0}, {c2p42k1w, c2p42c, c2p42k1}, {c2p42k2w, c2p42c, c2p42k2}, {c2p42k3w, c2p42c, c2p42k3}, {c2p42k4w, c2p42c, c2p42k4}, {c2p42k5w, c2p42c, c2p42k5}, {c2p42k6w, c2p42c, c2p42k6}, {c2p42k7w, c2p42c, c2p42k7}, {c2p42k8w, c2p42c, c2p42k8}, {c2p42k9w, c2p42c, c2p42k9}, {c2p42k10w, c2p42c, c2p42k10}, {c2p42k11w, c2p42c, c2p42k11}, {c2p42k12w, c2p42c, c2p42k12}, {c2p42k13w, c2p42c, c2p42k13}};
// chip 2, words 260 to 263
void c2p43k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[260]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[261]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[262]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p43k0w[] = {0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0, 0};
void c2p43k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[260]) >> 15));
  c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[261]) >> 15));
  { const u32 x = (c.eramAt + c.address[253]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[262]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p43k1w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x7f0, 0x80000, 0, 0};
void c2p43k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[102], c.coefficient[260]) >> 14);
  c.eramData = c.eramWrite; const i32 s1 = m[82] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[261]) >> 15);
  { const u32 x = (c.eramAt + c.address[253]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[262]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p43k2w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x493066, 0x2c52, 0, 0};
void c2p43k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[102], c.coefficient[260]) >> 14);
  c.eramData = c.eramWrite; const i32 s1 = m[82] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[261]) >> 15);
  { const u32 x = (c.eramAt + c.address[253]) & mask; c.eramRead = e[x]; } const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[262]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p43k3w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x493066, 0x2c52, 0x7f4, 0};
void c2p43k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[102], c.coefficient[260]) >> 14);
  c.eramData = c.eramWrite; const i32 s1 = m[82] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[261]) >> 15);
  { const u32 x = (c.eramAt + c.address[253]) & mask; c.eramRead = e[x]; } const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[262]) >> 15));
  const i32 s3 = sat(v0); c.eramWrite = s3;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p43k4w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x493066, 0x2c52, 0x7f4, 0x78b};
void c2p43k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[102], c.coefficient[260]) >> 14);
  c.eramData = c.eramWrite; const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[261]) >> 15));
  { const u32 x = (c.eramAt + c.address[253]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[262]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p43k5w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x493066, 0x80000, 0, 0};
void c2p43k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[260]) >> 15));
  c.tapLatch = c.tap; c.eramData = c.eramWrite; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[261]) >> 15));
  { const u32 x = (c.eramAt + c.address[253]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[262]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p43k6w[] = {0, 0, 0, 0x80000, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0, 0};
void c2p43k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[251]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(mul(m[102], c.coefficient[260]) >> 14);
  const i32 s1 = m[82] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[261]) >> 15);
  const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[262]) >> 15));
  const i32 s3 = sat(v0); c.eramWrite = s3;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p43k7w[] = {0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0, 0x493066, 0x2c52, 0x7f4, 0x78b};
void c2p43k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[251]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[260]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[261]) >> 15));
  const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[262]) >> 15));
  const i32 s3 = sat(b0); c.eramWrite = s3;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p43k8w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0, 0x7f4, 0x78b};
void c2p43k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[251]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[260]) >> 15));
  c.tapLatch = c.tap; const i32 s1 = m[0] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[261]) >> 15);
  const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[262]) >> 15));
  const i32 s3 = sat(b0); c.eramWrite = s3;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p43k9w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x2c00, 0x7f4, 0x78b};
void c2p43k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[251]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[260]) >> 15));
  c.tapLatch = c.tap; const i32 s1 = m[82] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[261]) >> 15);
  const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[262]) >> 15));
  const i32 s3 = sat(b0); c.eramWrite = s3;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p43k10w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x2c52, 0x7f4, 0x78b};
void c2p43k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[251]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[260]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[261]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[262]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p43k11w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0, 0};
void c2p43k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[251]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[260]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[261]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[262]) >> 15));
  const i32 s3 = sat(b0); c.eramWrite = s3;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p43k12w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0, 0x78b};
void c2p43k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[251]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[260]) >> 15));
  c.tapLatch = c.tap; const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[261]) >> 15));
  const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[262]) >> 15));
  const i32 s3 = sat(b0); c.eramWrite = s3;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p43k13w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0x7f4, 0x78b};
void c2p43k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[251]) & mask; c.eramRead = e[x]; } const i32 s0 = m[496] = c.eramRead; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[260]) >> 14));
  c.tapLatch = c.tap; const i32 s1 = m[82] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[261]) >> 15);
  const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[262]) >> 15));
  const i32 s3 = sat(b0); c.eramWrite = s3;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p43k14w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x4907f0, 0x2c52, 0x7f4, 0x78b};
void c2p43k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[251]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(mul(m[102], c.coefficient[260]) >> 14);
  c.tapLatch = c.tap; const i32 s1 = m[82] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[261]) >> 15);
  const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[262]) >> 15));
  const i32 s3 = sat(v0); c.eramWrite = s3;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p43k15w[] = {0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x493066, 0x2c52, 0x7f4, 0x78b};
void c2p43k16(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  { const u32 x = (c.eramAt + c.address[251]) & mask; c.eramRead = e[x]; } const i32 v0 = wr(mul(m[102], c.coefficient[260]) >> 14);
  c.eramData = c.eramWrite; const i32 s1 = m[82] = sat(a1); const i32 v1 = wr(mul(s1, c.coefficient[261]) >> 15);
  { const u32 x = (c.eramAt + c.address[253]) & mask; c.eramRead = e[x]; } const i32 s2 = m[500] = c.eramRead; const i32 v2 = wr(v1 + (mul(s2, c.coefficient[262]) >> 15));
  const i32 s3 = sat(v0); c.eramWrite = s3;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v1; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p43k16w[] = {0, 0x80000, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x493066, 0x2c52, 0x7f4, 0x78b};
const i16 c2p43c[] = {0, 0, 0, 0};
const u32 c2p43f[] = {0x7};
const CspKind c2p43[] = {{c2p43k0w, c2p43c, c2p43k0}, {c2p43k1w, c2p43c, c2p43k1}, {c2p43k2w, c2p43c, c2p43k2}, {c2p43k3w, c2p43c, c2p43k3}, {c2p43k4w, c2p43c, c2p43k4}, {c2p43k5w, c2p43c, c2p43k5}, {c2p43k6w, c2p43c, c2p43k6}, {c2p43k7w, c2p43c, c2p43k7}, {c2p43k8w, c2p43c, c2p43k8}, {c2p43k9w, c2p43c, c2p43k9}, {c2p43k10w, c2p43c, c2p43k10}, {c2p43k11w, c2p43c, c2p43k11}, {c2p43k12w, c2p43c, c2p43k12}, {c2p43k13w, c2p43c, c2p43k13}, {c2p43k14w, c2p43c, c2p43k14}, {c2p43k15w, c2p43c, c2p43k15}, {c2p43k16w, c2p43c, c2p43k16}};
// chip 2, words 264 to 268
void c2p44k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[265]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[266]) >> 15));
  const i32 v4 = wr(v2 + (mul(m[0], c.coefficient[268]) >> 15));
  c.hist[0][0] = v4; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p44k0w[] = {0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0, 0};
void c2p44k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[265]) >> 15));
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[266]) >> 15));
  c.eramData = c.eramWrite; const i32 v4 = wr(v2 + (mul(m[0], c.coefficient[268]) >> 15));
  c.hist[0][0] = v4; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p44k1w[] = {0, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0x7f0, 0x80000, 0, 0};
void c2p44k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s1 = m[82] = sat(a1); const i32 v1 = wr(mul(s1, c.factor(265)) >> 15);
  const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[266]) >> 15));
  c.eramData = c.eramWrite; const i32 v4 = wr(v2 + (mul(m[0], c.coefficient[268]) >> 15));
  c.hist[0][0] = v4; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p44k2w[] = {0, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0xcc52, 0x80000, 0, 0};
void c2p44k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s1 = m[82] = sat(a1); const i32 v1 = wr(mul(s1, c.factor(265)) >> 15);
  const i32 v2 = wr(mul(m[103], c.coefficient[266]) >> 15);
  c.eramData = c.eramWrite; const i32 v4 = wr(v1 + (mul(m[0], c.coefficient[268]) >> 15));
  c.hist[0][0] = v4; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v2; c.hist[1][1] = v2; c.hist[1][2] = v2;
}
const u32 c2p44k3w[] = {0, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0xcc52, 0x83067, 0, 0};
void c2p44k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s1 = m[82] = sat(a1); const i32 v1 = wr(mul(s1, c.factor(265)) >> 15);
  const i32 v2 = wr(mul(m[103], c.coefficient[266]) >> 14);
  c.eramData = c.eramWrite; const i32 v4 = wr(v1 + (mul(m[0], c.coefficient[268]) >> 15));
  c.hist[0][0] = v4; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v2; c.hist[1][1] = v2; c.hist[1][2] = v2;
}
const u32 c2p44k4w[] = {0, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0xcc52, 0x493067, 0, 0};
void c2p44k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s1 = m[82] = sat(a1); const i32 v1 = wr(mul(s1, c.factor(265)) >> 15);
  const i32 v2 = wr(mul(m[103], c.coefficient[266]) >> 14);
  c.eramData = c.eramWrite; const i32 s4 = m[82] = sat(v1); const i32 v4 = wr(mul(s4, c.factor(268)) >> 15);
  c.hist[0][0] = v4; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v2; c.hist[1][1] = v2; c.hist[1][2] = v2;
}
const u32 c2p44k5w[] = {0, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0xcc52, 0x493067, 0, 0xcc52};
void c2p44k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[265]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[266]) >> 15));
  c.eramData = c.eramWrite; const i32 v4 = wr(v2 + (mul(m[0], c.coefficient[268]) >> 15));
  c.hist[0][0] = v4; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p44k6w[] = {0, 0, 0, 0, 0, 0, 0x480000, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0, 0};
void c2p44k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[256]) & mask; c.eramRead = e[x]; } const i32 s1 = m[82] = sat(a1); const i32 v1 = wr(mul(s1, c.factor(265)) >> 15);
  const i32 v2 = wr(mul(m[103], c.coefficient[266]) >> 14);
  const i32 s4 = m[82] = sat(v1); const i32 v4 = wr(mul(s4, c.factor(268)) >> 15);
  c.hist[0][0] = v4; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v2; c.hist[1][1] = v2; c.hist[1][2] = v2;
}
const u32 c2p44k7w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0, 0xcc52, 0x493067, 0, 0xcc52};
void c2p44k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[256]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[265]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[266]) >> 15));
  const i32 v4 = wr(v2 + (mul(m[0], c.coefficient[268]) >> 15));
  c.hist[0][0] = v4; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p44k8w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0, 0};
void c2p44k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[256]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[265]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v1 + (mul(m[0], c.coefficient[266]) >> 15));
  const i32 s4 = m[82] = sat(v1); const i32 v4 = wr(mul(s4, c.factor(268)) >> 15);
  c.hist[0][0] = v4; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p44k9w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0, 0xcc52};
void c2p44k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[256]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[265]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(mul(m[103], c.coefficient[266]) >> 14);
  const i32 s4 = m[82] = sat(v1); const i32 v4 = wr(mul(s4, c.factor(268)) >> 15);
  c.hist[0][0] = v4; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v2; c.hist[1][1] = v2; c.hist[1][2] = v2;
}
const u32 c2p44k10w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x493067, 0, 0xcc52};
void c2p44k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[256]) & mask; c.eramRead = e[x]; } const i32 s1 = m[82] = sat(a1); const i32 v1 = wr(mul(s1, c.factor(265)) >> 15);
  c.tapLatch = c.tap; const i32 v2 = wr(mul(m[103], c.coefficient[266]) >> 14);
  const i32 s4 = m[82] = sat(v1); const i32 v4 = wr(mul(s4, c.factor(268)) >> 15);
  c.hist[0][0] = v4; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v2; c.hist[1][1] = v2; c.hist[1][2] = v2;
}
const u32 c2p44k11w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0xcc52, 0x493067, 0, 0xcc52};
void c2p44k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[256]) & mask; c.eramRead = e[x]; } const i32 s1 = m[240] = sat(a1); const i32 v1 = wr(mul(s1, c.factor(265)) >> 15);
  c.tapLatch = c.tap; const i32 v2 = wr(mul(m[103], c.coefficient[266]) >> 14);
  const i32 s4 = m[82] = sat(v1); const i32 v4 = wr(mul(s4, c.factor(268)) >> 15);
  c.hist[0][0] = v4; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v2; c.hist[1][1] = v2; c.hist[1][2] = v2;
}
const u32 c2p44k12w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0xccf0, 0x493067, 0, 0xcc52};
void c2p44k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  c.tapLatch = c.tap; { const u32 x = (c.eramAt + c.address[256]) & mask; c.eramRead = e[x]; } const i32 s1 = m[82] = sat(a1); const i32 v1 = wr(mul(s1, c.factor(265)) >> 15);
  const i32 v2 = wr(mul(m[103], c.coefficient[266]) >> 14);
  c.eramData = c.eramWrite; const i32 s4 = m[82] = sat(v1); const i32 v4 = wr(mul(s4, c.factor(268)) >> 15);
  c.hist[0][0] = v4; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v2; c.hist[1][1] = v2; c.hist[1][2] = v2;
}
const u32 c2p44k13w[] = {0, 0, 0x80000, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0xcc52, 0x493067, 0, 0xcc52};
const i16 c2p44c[] = {0, 0, 0, 0, 0};
const u32 c2p44f[] = {0x16};
const CspKind c2p44[] = {{c2p44k0w, c2p44c, c2p44k0}, {c2p44k1w, c2p44c, c2p44k1}, {c2p44k2w, c2p44c, c2p44k2}, {c2p44k3w, c2p44c, c2p44k3}, {c2p44k4w, c2p44c, c2p44k4}, {c2p44k5w, c2p44c, c2p44k5}, {c2p44k6w, c2p44c, c2p44k6}, {c2p44k7w, c2p44c, c2p44k7}, {c2p44k8w, c2p44c, c2p44k8}, {c2p44k9w, c2p44c, c2p44k9}, {c2p44k10w, c2p44c, c2p44k10}, {c2p44k11w, c2p44c, c2p44k11}, {c2p44k12w, c2p44c, c2p44k12}, {c2p44k13w, c2p44c, c2p44k13}};
// chip 2, words 269 to 271
void c2p45k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = sat(b2); c.eramWrite = s0;
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[270]) >> 15));
  c.tapLatch = c.tap; const i32 s2 = m[82] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p45k0w[] = {0, 0, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0x78b, 0, 0xc52};
void c2p45k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[261]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[270]) >> 15));
  c.tapLatch = c.tap; const i32 s2 = m[82] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p45k1w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0xc52};
void c2p45k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[261]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[270]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p45k2w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0};
void c2p45k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[261]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[270]) >> 15));
  c.tapLatch = c.tap; const i32 s2 = m[0] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p45k3w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0xc00};
void c2p45k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[261]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[270]) >> 15));
  c.tapLatch = c.tap; const i32 s2 = m[82] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p45k4w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0xc52};
void c2p45k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[261]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[270]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p45k5w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p45k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[261]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[270]) >> 15));
  c.tapLatch = c.tap; const i32 s2 = m[82] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p45k6w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x700, 0, 0xc52};
void c2p45k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = sat(b2); c.eramWrite = s0;
  { const u32 x = (c.eramAt + c.address[261]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[270]) >> 15));
  c.tapLatch = c.tap; const i32 s2 = m[82] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p45k7w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x78b, 0, 0xc52};
void c2p45k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 s0 = sat(b2); c.eramWrite = s0;
  { const u32 x = (c.eramAt + c.address[261]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[270]) >> 15));
  c.tapLatch = c.tap; const i32 s2 = m[82] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p45k8w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x480000, 0, 0, 0x78b, 0, 0xc52};
void c2p45k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  e[(c.eramAt + c.address[260]) & mask] = c.eramData & c.wordMask; const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[270]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p45k9w[] = {0, 0x480000, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
void c2p45k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  e[(c.eramAt + c.address[260]) & mask] = c.eramData & c.wordMask; const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[270]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p45k10w[] = {0, 0x480000, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0x7f0, 0x80000};
void c2p45k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = sat(b2); c.eramWrite = s0;
  e[(c.eramAt + c.address[260]) & mask] = c.eramData & c.wordMask; const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[270]) >> 15));
  c.tapLatch = c.tap; const i32 s2 = m[82] = sat(a0);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p45k11w[] = {0, 0x480000, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0x78b, 0, 0xc52};
void c2p45k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = sat(b2); c.eramWrite = s0;
  e[(c.eramAt + c.address[260]) & mask] = c.eramData & c.wordMask; const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[270]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p45k12w[] = {0, 0x480000, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0x78b, 0, 0x80000};
void c2p45k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = sat(b2); c.eramWrite = s0;
  e[(c.eramAt + c.address[260]) & mask] = c.eramData & c.wordMask; const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[270]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p45k13w[] = {0, 0x480000, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0x78b, 0x7f0, 0x80000};
void c2p45k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[261]) & mask; e[x] = c.eramData & c.wordMask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[270]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p45k14w[] = {0, 0x480000, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000};
const i16 c2p45c[] = {0, 0, 0};
const u32 c2p45f[] = {0x2};
const CspKind c2p45[] = {{c2p45k0w, c2p45c, c2p45k0}, {c2p45k1w, c2p45c, c2p45k1}, {c2p45k2w, c2p45c, c2p45k2}, {c2p45k3w, c2p45c, c2p45k3}, {c2p45k4w, c2p45c, c2p45k4}, {c2p45k5w, c2p45c, c2p45k5}, {c2p45k6w, c2p45c, c2p45k6}, {c2p45k7w, c2p45c, c2p45k7}, {c2p45k8w, c2p45c, c2p45k8}, {c2p45k9w, c2p45c, c2p45k9}, {c2p45k10w, c2p45c, c2p45k10}, {c2p45k11w, c2p45c, c2p45k11}, {c2p45k12w, c2p45c, c2p45k12}, {c2p45k13w, c2p45c, c2p45k13}, {c2p45k14w, c2p45c, c2p45k14}};
// chip 2, words 272 to 277
void c2p46k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[104], c.coefficient[272]) >> 14);
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[266]) & mask; c.eramRead = e[x]; } const i32 s3 = sat(v0); c.eramWrite = s3; const i32 v3 = wr(a0 + (mul(s3, c.coefficient[275]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = v3; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p46k0w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0x493068, 0, 0, 0x78b, 0, 0};
void c2p46k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[272]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[266]) & mask; c.eramRead = e[x]; } const i32 s3 = sat(b0); c.eramWrite = s3; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[275]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = v3; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p46k1w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x78b, 0, 0};
void c2p46k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[272]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[266]) & mask; c.eramRead = e[x]; } const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[275]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = v3; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p46k2w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0, 0};
void c2p46k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[272]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[266]) & mask; c.eramRead = e[x]; } const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[275]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = v3; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p46k3w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p46k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[104], c.coefficient[272]) >> 14);
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[266]) & mask; c.eramRead = e[x]; } const i32 s3 = sat(v0); c.eramWrite = s3; const i32 v3 = wr(a0 + (mul(s3, c.coefficient[275]) >> 15));
  c.tapLatch = c.tap;
  c.tapLatch = c.tap;
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = v3; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p46k4w[] = {0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0x493068, 0, 0, 0x78b, 0, 0};
void c2p46k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[272]) >> 15));
  c.eramData = c.eramWrite;
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[275]) >> 15));
  e[(c.eramAt + c.address[266]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = v3; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p46k5w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0, 0, 0, 0x7f0, 0x80000, 0};
void c2p46k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[104], c.coefficient[272]) >> 14);
  c.eramData = c.eramWrite;
  const i32 s3 = sat(v0); c.eramWrite = s3; const i32 v3 = wr(a0 + (mul(s3, c.coefficient[275]) >> 15));
  e[(c.eramAt + c.address[266]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap;
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = v3; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p46k6w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x493068, 0, 0, 0x78b, 0, 0};
void c2p46k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[104], c.coefficient[272]) >> 14);
  c.eramData = c.eramWrite;
  const i32 s3 = sat(v0); c.eramWrite = s3; const i32 v3 = wr(a0 + (mul(s3, c.coefficient[275]) >> 15));
  e[(c.eramAt + c.address[266]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap;
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = v3; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p46k7w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x493068, 0, 0, 0x78b, 0x80000, 0};
void c2p46k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[104], c.coefficient[272]) >> 14);
  c.eramData = c.eramWrite;
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(a0 + (mul(s3, c.coefficient[275]) >> 15));
  e[(c.eramAt + c.address[266]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap;
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = v3; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p46k8w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x493068, 0, 0, 0x7f0, 0x80000, 0};
void c2p46k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[272]) >> 15));
  c.eramData = c.eramWrite;
  const i32 s3 = m[496] = c.eramRead; const i32 v3 = wr(v0 + (mul(s3, c.coefficient[275]) >> 15));
  c.tapLatch = c.tap; e[(c.eramAt + c.address[266]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v3; c.hist[0][1] = v3; c.hist[0][2] = v3; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p46k9w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0};
const i16 c2p46c[] = {0, 0, 0, 0, 0, 0};
const u32 c2p46f[] = {0x9};
const CspKind c2p46[] = {{c2p46k0w, c2p46c, c2p46k0}, {c2p46k1w, c2p46c, c2p46k1}, {c2p46k2w, c2p46c, c2p46k2}, {c2p46k3w, c2p46c, c2p46k3}, {c2p46k4w, c2p46c, c2p46k4}, {c2p46k5w, c2p46c, c2p46k5}, {c2p46k6w, c2p46c, c2p46k6}, {c2p46k7w, c2p46c, c2p46k7}, {c2p46k8w, c2p46c, c2p46k8}, {c2p46k9w, c2p46c, c2p46k9}};
// chip 2, words 278 to 283
void c2p47k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[278]) >> 15));
  const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v0 + (mul(s2, c.coefficient[280]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p47k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0, 0};
void c2p47k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[278]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v0 + (mul(s2, c.coefficient[280]) >> 15));
  e[(c.eramAt + c.address[272]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p47k1w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0, 0, 0x7f0, 0x80000, 0, 0};
void c2p47k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[105], c.coefficient[278]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v0 + (mul(s2, c.coefficient[280]) >> 15));
  e[(c.eramAt + c.address[272]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p47k2w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x69, 0, 0x7f0, 0x80000, 0, 0};
void c2p47k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[105], c.coefficient[278]) >> 14);
  c.eramData = c.eramWrite; const i32 v2 = wr(a0 + (mul(m[0], c.coefficient[280]) >> 15));
  const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[272]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p47k3w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x493069, 0, 0, 0x78b, 0, 0};
void c2p47k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[105], c.coefficient[278]) >> 14);
  c.eramData = c.eramWrite; const i32 v2 = wr(a0 + (mul(m[0], c.coefficient[280]) >> 15));
  e[(c.eramAt + c.address[272]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p47k4w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x493069, 0, 0, 0x80000, 0, 0};
void c2p47k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[105], c.coefficient[278]) >> 14);
  c.eramData = c.eramWrite; const i32 v2 = wr(a0 + (mul(m[0], c.coefficient[280]) >> 15));
  e[(c.eramAt + c.address[272]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p47k5w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x493069, 0, 0, 0x8008b, 0, 0};
void c2p47k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[105], c.coefficient[278]) >> 14);
  c.eramData = c.eramWrite; const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(a0 + (mul(s2, c.coefficient[280]) >> 15));
  e[(c.eramAt + c.address[272]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p47k6w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x493069, 0, 0x7f0, 0x80000, 0, 0};
void c2p47k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[278]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v0 + (mul(s2, c.coefficient[280]) >> 15));
  c.tapLatch = c.tap;
  e[(c.eramAt + c.address[272]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p47k7w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0, 0};
void c2p47k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[105], c.coefficient[278]) >> 14);
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[271]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(a0 + (mul(m[0], c.coefficient[280]) >> 15));
  const i32 s3 = sat(v0); c.eramWrite = s3;
  c.tapLatch = c.tap;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p47k8w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0x493069, 0, 0, 0x78b, 0, 0};
void c2p47k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[278]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[271]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[280]) >> 15));
  c.tapLatch = c.tap; const i32 s3 = sat(b0); c.eramWrite = s3;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p47k9w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0x78b, 0, 0};
void c2p47k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[278]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[271]) & mask; c.eramRead = e[x]; } const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v0 + (mul(s2, c.coefficient[280]) >> 15));
  c.tapLatch = c.tap; const i32 s3 = sat(b0); c.eramWrite = s3;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p47k10w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x78b, 0, 0};
void c2p47k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[278]) >> 15));
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[271]) & mask; c.eramRead = e[x]; } const i32 s2 = m[496] = c.eramRead; const i32 v2 = wr(v0 + (mul(s2, c.coefficient[280]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p47k11w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0x80000, 0, 0};
void c2p47k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[105], c.coefficient[278]) >> 14);
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[271]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(a0 + (mul(m[0], c.coefficient[280]) >> 15));
  c.tapLatch = c.tap; const i32 s3 = sat(v0); c.eramWrite = s3;
  c.tapLatch = c.tap;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p47k12w[] = {0, 0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0x493069, 0, 0, 0x78b, 0, 0};
void c2p47k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[105], c.coefficient[278]) >> 14);
  c.eramData = c.eramWrite;
  c.eramData = c.eramWrite; { const u32 x = (c.eramAt + c.address[271]) & mask; c.eramRead = e[x]; } const i32 v2 = wr(a0 + (mul(m[0], c.coefficient[280]) >> 15));
  const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[272]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap;
  c.hist[0][0] = v2; c.hist[0][1] = v2; c.hist[0][2] = v2; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p47k13w[] = {0, 0, 0, 0x80000, 0x480000, 0, 0, 0, 0, 0, 0x493069, 0, 0, 0x78b, 0, 0};
const i16 c2p47c[] = {0, 0, 0, 0, 0, 0};
const u32 c2p47f[] = {0x5};
const CspKind c2p47[] = {{c2p47k0w, c2p47c, c2p47k0}, {c2p47k1w, c2p47c, c2p47k1}, {c2p47k2w, c2p47c, c2p47k2}, {c2p47k3w, c2p47c, c2p47k3}, {c2p47k4w, c2p47c, c2p47k4}, {c2p47k5w, c2p47c, c2p47k5}, {c2p47k6w, c2p47c, c2p47k6}, {c2p47k7w, c2p47c, c2p47k7}, {c2p47k8w, c2p47c, c2p47k8}, {c2p47k9w, c2p47c, c2p47k9}, {c2p47k10w, c2p47c, c2p47k10}, {c2p47k11w, c2p47c, c2p47k11}, {c2p47k12w, c2p47c, c2p47k12}, {c2p47k13w, c2p47c, c2p47k13}};
// chip 2, words 284 to 288
void c2p48k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[284]) >> 15));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[285]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p48k0w[] = {0, 0, 0, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0, 0, 0};
void c2p48k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[284]) >> 15));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[285]) >> 15));
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[278]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p48k1w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0, 0x7f0, 0, 0, 0};
void c2p48k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[106], c.coefficient[284]) >> 15);
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[285]) >> 15));
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[278]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p48k2w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x306a, 0x7f0, 0, 0, 0};
void c2p48k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[106], c.coefficient[284]) >> 14);
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[285]) >> 15));
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[278]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p48k3w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306a, 0, 0, 0, 0};
void c2p48k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[106], c.coefficient[284]) >> 14);
  const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[285]) >> 15));
  c.eramData = c.eramWrite;
  const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[278]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p48k4w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306a, 0, 0, 0x78b, 0};
void c2p48k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[106], c.coefficient[284]) >> 14);
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[285]) >> 15));
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[278]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p48k5w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306a, 0x7f0, 0, 0, 0};
void c2p48k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[284]) >> 15));
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[285]) >> 15));
  c.tapLatch = c.tap; c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[278]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p48k6w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0, 0, 0};
void c2p48k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(mul(m[106], c.coefficient[284]) >> 14);
  { const u32 x = (c.eramAt + c.address[276]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[285]) >> 15));
  const i32 s3 = sat(v0); c.eramWrite = s3;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p48k7w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0x49306a, 0, 0, 0x78b, 0};
void c2p48k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[284]) >> 15));
  { const u32 x = (c.eramAt + c.address[276]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[285]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = sat(b0); c.eramWrite = s3;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p48k8w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0, 0, 0x78b, 0};
void c2p48k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[284]) >> 15));
  { const u32 x = (c.eramAt + c.address[276]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(v0 + (mul(m[240], c.coefficient[285]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = sat(b0); c.eramWrite = s3;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p48k9w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0xf0, 0, 0x78b, 0};
void c2p48k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[284]) >> 15));
  { const u32 x = (c.eramAt + c.address[276]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[285]) >> 15));
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p48k10w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0, 0, 0};
void c2p48k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[284]) >> 15));
  { const u32 x = (c.eramAt + c.address[276]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(v0 + (mul(s1, c.coefficient[285]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = sat(b0); c.eramWrite = s3;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p48k11w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0, 0x7f0, 0, 0x78b, 0};
void c2p48k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(mul(m[0], c.coefficient[284]) >> 14);
  { const u32 x = (c.eramAt + c.address[276]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[285]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = sat(v0); c.eramWrite = s3;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p48k12w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x493000, 0, 0, 0x78b, 0};
void c2p48k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(mul(m[106], c.coefficient[284]) >> 14);
  { const u32 x = (c.eramAt + c.address[276]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[285]) >> 15));
  c.tapLatch = c.tap;
  const i32 s3 = sat(v0); c.eramWrite = s3;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p48k13w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0x80000, 0, 0, 0x49306a, 0, 0, 0x78b, 0};
void c2p48k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite; const i32 v0 = wr(mul(m[106], c.coefficient[284]) >> 14);
  { const u32 x = (c.eramAt + c.address[276]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(a0 + (mul(m[0], c.coefficient[285]) >> 15));
  c.eramData = c.eramWrite;
  const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[278]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p48k14w[] = {0, 0, 0x80000, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306a, 0, 0, 0x78b, 0};
const i16 c2p48c[] = {0, 0, 0, 0, 0};
const u32 c2p48f[] = {0x3};
const CspKind c2p48[] = {{c2p48k0w, c2p48c, c2p48k0}, {c2p48k1w, c2p48c, c2p48k1}, {c2p48k2w, c2p48c, c2p48k2}, {c2p48k3w, c2p48c, c2p48k3}, {c2p48k4w, c2p48c, c2p48k4}, {c2p48k5w, c2p48c, c2p48k5}, {c2p48k6w, c2p48c, c2p48k6}, {c2p48k7w, c2p48c, c2p48k7}, {c2p48k8w, c2p48c, c2p48k8}, {c2p48k9w, c2p48c, c2p48k9}, {c2p48k10w, c2p48c, c2p48k10}, {c2p48k11w, c2p48c, c2p48k11}, {c2p48k12w, c2p48c, c2p48k12}, {c2p48k13w, c2p48c, c2p48k13}, {c2p48k14w, c2p48c, c2p48k14}};
// chip 2, words 289 to 294
void c2p49k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[290]) >> 15));
  const i32 s4 = m[82] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[293]) >> 15);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v4; c.hist[1][1] = v4; c.hist[1][2] = b0;
}
const u32 c2p49k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x7f0, 0, 0, 0x3c52, 0};
void c2p49k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[290]) >> 15));
  c.eramData = c.eramWrite;
  const i32 s4 = m[82] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[293]) >> 15);
  e[(c.eramAt + c.address[284]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v4; c.hist[1][1] = v4; c.hist[1][2] = b0;
}
const u32 c2p49k1w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x7f0, 0, 0, 0x3c52, 0};
void c2p49k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 v1 = wr(mul(m[107], c.coefficient[290]) >> 14);
  c.eramData = c.eramWrite;
  const i32 s4 = sat(v1); c.eramWrite = s4; const i32 v4 = wr(a0 + (mul(s4, c.coefficient[293]) >> 15));
  e[(c.eramAt + c.address[284]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v4; c.hist[0][1] = v4; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p49k2w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306b, 0, 0, 0x78b, 0};
void c2p49k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 v1 = wr(mul(m[107], c.coefficient[290]) >> 14);
  c.eramData = c.eramWrite;
  const i32 s4 = m[82] = sat(a0); const i32 v4 = wr(mul(s4, c.coefficient[293]) >> 15);
  e[(c.eramAt + c.address[284]) & mask] = c.eramData & c.wordMask;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v4; c.hist[1][1] = v4; c.hist[1][2] = v1;
}
const u32 c2p49k3w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306b, 0, 0, 0x3c52, 0};
void c2p49k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[281]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[290]) >> 15));
  const i32 s4 = sat(b0); c.eramWrite = s4; const i32 v4 = wr(v1 + (mul(s4, c.coefficient[293]) >> 15));
  c.hist[0][0] = v4; c.hist[0][1] = v4; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p49k4w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0, 0x7f0, 0, 0, 0x78b, 0};
void c2p49k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[281]) & mask; c.eramRead = e[x]; } const i32 s1 = m[496] = c.eramRead; const i32 v1 = wr(a0 + (mul(s1, c.coefficient[290]) >> 15));
  const i32 s4 = m[82] = sat(v1); const i32 v4 = wr(mul(s4, c.coefficient[293]) >> 15);
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][0] = v4; c.hist[1][1] = v4; c.hist[1][2] = b0;
}
const u32 c2p49k5w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0, 0x7f0, 0, 0, 0x3c52, 0};
void c2p49k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[281]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(mul(m[107], c.coefficient[290]) >> 14);
  const i32 s4 = sat(v1); c.eramWrite = s4; const i32 v4 = wr(a0 + (mul(s4, c.coefficient[293]) >> 15));
  c.hist[0][0] = v4; c.hist[0][1] = v4; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p49k6w[] = {0, 0, 0x80000, 0, 0, 0, 0, 0, 0, 0, 0, 0x49306b, 0, 0, 0x78b, 0};
void c2p49k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; c.eramData = c.eramWrite;
  { const u32 x = (c.eramAt + c.address[281]) & mask; c.eramRead = e[x]; } const i32 v1 = wr(mul(m[107], c.coefficient[290]) >> 14);
  c.eramData = c.eramWrite;
  const i32 s4 = sat(v1); c.eramWrite = s4; const i32 v4 = wr(a0 + (mul(s4, c.coefficient[293]) >> 15));
  e[(c.eramAt + c.address[284]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v4; c.hist[0][1] = v4; c.hist[0][2] = a0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p49k7w[] = {0, 0, 0x80000, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306b, 0, 0, 0x78b, 0};
const i16 c2p49c[] = {0, 0, 0, 0, 0, 0};
const u32 c2p49f[] = {0x12};
const CspKind c2p49[] = {{c2p49k0w, c2p49c, c2p49k0}, {c2p49k1w, c2p49c, c2p49k1}, {c2p49k2w, c2p49c, c2p49k2}, {c2p49k3w, c2p49c, c2p49k3}, {c2p49k4w, c2p49c, c2p49k4}, {c2p49k5w, c2p49c, c2p49k5}, {c2p49k6w, c2p49c, c2p49k6}, {c2p49k7w, c2p49c, c2p49k7}};
// chip 2, words 295 to 298
void c2p50k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[295]) >> 15));
  const i32 v1 = wr(mul(m[108], c.coefficient[296]) >> 14);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p50k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x49306c, 0, 0};
void c2p50k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[83], c.coefficient[295]) >> 14);
  const i32 s1 = m[82] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(296)) >> 15);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p50k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x492053, 0xde52, 0, 0};
void c2p50k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[83], c.coefficient[295]) >> 14);
  const i32 s1 = m[82] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(296)) >> 15);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p50k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x492053, 0xde52, 0, 0x83};
void c2p50k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[83], c.coefficient[295]) >> 14);
  const i32 s1 = m[82] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(296)) >> 15);
  const i32 s3 = sat(v0); c.eramWrite = s3;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p50k3w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x492053, 0xde52, 0, 0x783};
void c2p50k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[83], c.coefficient[295]) >> 14);
  const i32 v1 = wr(mul(m[82], c.coefficient[296]) >> 14);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p50k4w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x492053, 0x493052, 0, 0};
void c2p50k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[83], c.coefficient[295]) >> 14);
  const i32 v1 = wr(mul(m[108], c.coefficient[296]) >> 14);
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p50k5w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x492053, 0x49306c, 0, 0};
void c2p50k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[295]) >> 15));
  const i32 s1 = m[82] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(296)) >> 15);
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p50k6w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0xde52, 0, 0x783};
void c2p50k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[295]) >> 15));
  const i32 v1 = wr(mul(m[108], c.coefficient[296]) >> 14);
  c.eramData = c.eramWrite;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p50k7w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306c, 0, 0};
void c2p50k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[295]) >> 15));
  const i32 v1 = wr(mul(m[108], c.coefficient[296]) >> 14);
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p50k8w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306c, 0, 0x783};
void c2p50k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[295]) >> 14));
  const i32 s1 = m[82] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(296)) >> 15);
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p50k9w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0x490000, 0xde52, 0, 0x783};
void c2p50k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(mul(m[83], c.coefficient[295]) >> 14);
  const i32 s1 = m[82] = sat(b1); const i32 v1 = wr(mul(s1, c.factor(296)) >> 15);
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p50k10w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0x492053, 0xde52, 0, 0x783};
const i16 c2p50c[] = {0, 0, 0, 0};
const u32 c2p50f[] = {0x3};
const CspKind c2p50[] = {{c2p50k0w, c2p50c, c2p50k0}, {c2p50k1w, c2p50c, c2p50k1}, {c2p50k2w, c2p50c, c2p50k2}, {c2p50k3w, c2p50c, c2p50k3}, {c2p50k4w, c2p50c, c2p50k4}, {c2p50k5w, c2p50c, c2p50k5}, {c2p50k6w, c2p50c, c2p50k6}, {c2p50k7w, c2p50c, c2p50k7}, {c2p50k8w, c2p50c, c2p50k8}, {c2p50k9w, c2p50c, c2p50k9}, {c2p50k10w, c2p50c, c2p50k10}};
// chip 2, words 299 to 301
void c2p51k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = sat(b2); c.eramWrite = s0; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[299]) >> 15));
  c.tapLatch = c.tap; const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[301]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p51k0w[] = {0, 0, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0x78b, 0, 0};
void c2p51k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[338], c.coefficient[299]) >> 15));
  c.tapLatch = c.tap;
  const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[301]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p51k1w[] = {0, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0x752, 0, 0};
void c2p51k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = sat(b2); c.eramWrite = s0; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[299]) >> 15));
  c.tapLatch = c.tap;
  const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[301]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p51k2w[] = {0, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0x78b, 0, 0};
void c2p51k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[82] = sat(b2); const i32 v0 = wr(mul(s0, c.factor(299)) >> 15);
  c.tapLatch = c.tap;
  const i32 v2 = wr(a0 + (mul(m[0], c.coefficient[301]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p51k3w[] = {0, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0xde52, 0, 0};
void c2p51k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[82] = sat(b2); const i32 v0 = wr(mul(s0, c.factor(299)) >> 15);
  c.tapLatch = c.tap;
  const i32 v2 = wr(a0 + (mul(m[84], c.coefficient[301]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p51k4w[] = {0, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0xde52, 0, 0x54};
void c2p51k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[82] = sat(b2); const i32 v0 = wr(mul(s0, c.factor(299)) >> 15);
  c.tapLatch = c.tap;
  const i32 v2 = wr(mul(m[84], c.coefficient[301]) >> 14);
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p51k5w[] = {0, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0xde52, 0, 0x492054};
void c2p51k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = sat(b2); c.eramWrite = s0; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[299]) >> 15));
  c.tapLatch = c.tap;
  c.tapLatch = c.tap; const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[301]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p51k6w[] = {0, 0, 0, 0, 0, 0, 0x480000, 0x480000, 0, 0, 0x78b, 0, 0};
void c2p51k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[82] = sat(b2); const i32 v0 = wr(mul(s0, c.factor(299)) >> 15);
  e[(c.eramAt + c.address[290]) & mask] = c.eramData & c.wordMask;
  const i32 v2 = wr(mul(m[84], c.coefficient[301]) >> 14);
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p51k7w[] = {0, 0x480000, 0, 0, 0, 0, 0, 0, 0, 0, 0xde52, 0, 0x492054};
void c2p51k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = sat(b2); c.eramWrite = s0; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[299]) >> 15));
  e[(c.eramAt + c.address[290]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap; const i32 v2 = wr(v0 + (mul(m[0], c.coefficient[301]) >> 15));
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p51k8w[] = {0, 0x480000, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0x78b, 0, 0};
void c2p51k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = sat(b2); c.eramWrite = s0; const i32 v0 = wr(a0 + (mul(s0, c.coefficient[299]) >> 15));
  e[(c.eramAt + c.address[290]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap; const i32 v2 = wr(mul(m[84], c.coefficient[301]) >> 14);
  c.hist[0][0] = v2; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p51k9w[] = {0, 0x480000, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0x78b, 0, 0x492054};
void c2p51k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[82] = sat(b2); const i32 v0 = wr(mul(s0, c.factor(299)) >> 15);
  e[(c.eramAt + c.address[290]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap; const i32 v2 = wr(mul(m[84], c.coefficient[301]) >> 14);
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p51k10w[] = {0, 0x480000, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0xde52, 0, 0x492054};
void c2p51k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[139] = sat(b2); const i32 v0 = wr(mul(s0, c.factor(299)) >> 15);
  e[(c.eramAt + c.address[290]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap; const i32 v2 = wr(mul(m[84], c.coefficient[301]) >> 14);
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p51k11w[] = {0, 0x480000, 0, 0, 0, 0, 0, 0x480000, 0, 0, 0xde8b, 0, 0x492054};
void c2p51k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[82] = sat(b2); const i32 v0 = wr(mul(s0, c.factor(299)) >> 15);
  c.tapLatch = c.tap; e[(c.eramAt + c.address[290]) & mask] = c.eramData & c.wordMask;
  const i32 v2 = wr(mul(m[84], c.coefficient[301]) >> 14);
  c.hist[0][0] = v2; c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p51k12w[] = {0, 0x480000, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0xde52, 0, 0x492054};
const i16 c2p51c[] = {0, 0, 0};
const u32 c2p51f[] = {0x5};
const CspKind c2p51[] = {{c2p51k0w, c2p51c, c2p51k0}, {c2p51k1w, c2p51c, c2p51k1}, {c2p51k2w, c2p51c, c2p51k2}, {c2p51k3w, c2p51c, c2p51k3}, {c2p51k4w, c2p51c, c2p51k4}, {c2p51k5w, c2p51c, c2p51k5}, {c2p51k6w, c2p51c, c2p51k6}, {c2p51k7w, c2p51c, c2p51k7}, {c2p51k8w, c2p51c, c2p51k8}, {c2p51k9w, c2p51c, c2p51k9}, {c2p51k10w, c2p51c, c2p51k10}, {c2p51k11w, c2p51c, c2p51k11}, {c2p51k12w, c2p51c, c2p51k12}};
// chip 2, words 302 to 306
void c2p52k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[82] = sat(b2); const i32 v0 = wr(a0 + (mul(s0, c.coefficient[302]) >> 15));
  const i32 s2 = sat(a0); c.eramWrite = s2;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p52k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0x480000, 0xe52, 0, 0x783, 0, 0};
void c2p52k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[82] = sat(b2); const i32 v0 = wr(a0 + (mul(s0, c.coefficient[302]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = sat(a0); c.eramWrite = s2;
  e[(c.eramAt + c.address[296]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p52k1w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0xe52, 0, 0x783, 0, 0};
void c2p52k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[109], c.coefficient[302]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[296]) & mask] = c.eramData & c.wordMask;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p52k2w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306d, 0, 0, 0, 0};
void c2p52k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[109], c.coefficient[302]) >> 14);
  c.eramData = c.eramWrite;
  const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[296]) & mask] = c.eramData & c.wordMask;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p52k3w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306d, 0, 0, 0x78b, 0};
void c2p52k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[109], c.coefficient[302]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[296]) & mask] = c.eramData & c.wordMask;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p52k4w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306d, 0, 0x700, 0, 0};
void c2p52k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[109], c.coefficient[302]) >> 14);
  c.eramData = c.eramWrite; const i32 s2 = sat(a0); c.eramWrite = s2;
  e[(c.eramAt + c.address[296]) & mask] = c.eramData & c.wordMask;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p52k5w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306d, 0, 0x783, 0, 0};
void c2p52k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[82] = sat(b2); const i32 v0 = wr(a0 + (mul(s0, c.coefficient[302]) >> 15));
  c.eramData = c.eramWrite; const i32 s2 = sat(a0); c.eramWrite = s2;
  c.tapLatch = c.tap; e[(c.eramAt + c.address[296]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p52k6w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0x480000, 0xe52, 0, 0x783, 0, 0};
void c2p52k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[109], c.coefficient[302]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[295]) & mask] = c.eramData & c.wordMask; const i32 s3 = sat(v0); c.eramWrite = s3;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p52k7w[] = {0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0, 0x49306d, 0, 0, 0x78b, 0};
void c2p52k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[82] = sat(b2); const i32 v0 = wr(a0 + (mul(s0, c.coefficient[302]) >> 15));
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[295]) & mask] = c.eramData & c.wordMask; const i32 s3 = sat(b0); c.eramWrite = s3;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p52k8w[] = {0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x480000, 0xe52, 0, 0, 0x78b, 0};
void c2p52k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[82] = sat(b2); const i32 v0 = wr(a0 + (mul(s0, c.coefficient[302]) >> 15));
  c.eramData = c.eramWrite;
  const i32 s2 = sat(a0); c.eramWrite = s2;
  e[(c.eramAt + c.address[295]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p52k9w[] = {0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x480000, 0xe52, 0, 0x783, 0, 0};
void c2p52k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[82] = sat(b2); const i32 v0 = wr(a0 + (mul(s0, c.coefficient[302]) >> 15));
  c.eramData = c.eramWrite;
  const i32 s2 = sat(a0); c.eramWrite = s2;
  e[(c.eramAt + c.address[295]) & mask] = c.eramData & c.wordMask; const i32 s3 = sat(b0); c.eramWrite = s3;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p52k10w[] = {0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x480000, 0xe52, 0, 0x783, 0x78b, 0};
void c2p52k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[82] = sat(b2); const i32 v0 = wr(a0 + (mul(s0, c.coefficient[302]) >> 14));
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[295]) & mask] = c.eramData & c.wordMask; const i32 s3 = sat(b0); c.eramWrite = s3;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p52k11w[] = {0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x480000, 0x490e52, 0, 0, 0x78b, 0};
void c2p52k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[82], c.coefficient[302]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[295]) & mask] = c.eramData & c.wordMask; const i32 s3 = sat(v0); c.eramWrite = s3;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p52k12w[] = {0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x480000, 0x493052, 0, 0, 0x78b, 0};
void c2p52k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[109], c.coefficient[302]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[295]) & mask] = c.eramData & c.wordMask; const i32 s3 = sat(v0); c.eramWrite = s3;
  c.tapLatch = c.tap;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p52k13w[] = {0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x480000, 0x49306d, 0, 0, 0x78b, 0};
void c2p52k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[109], c.coefficient[302]) >> 14);
  c.eramData = c.eramWrite;
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[295]) & mask] = c.eramData & c.wordMask; const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[296]) & mask] = c.eramData & c.wordMask;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][0] = v0; c.hist[1][1] = v0; c.hist[1][2] = v0;
}
const u32 c2p52k14w[] = {0, 0, 0, 0x480000, 0x480000, 0, 0, 0, 0, 0, 0x49306d, 0, 0, 0x78b, 0};
const i16 c2p52c[] = {0, 0, 0, 0, 0};
const u32 c2p52f[] = {0x1};
const CspKind c2p52[] = {{c2p52k0w, c2p52c, c2p52k0}, {c2p52k1w, c2p52c, c2p52k1}, {c2p52k2w, c2p52c, c2p52k2}, {c2p52k3w, c2p52c, c2p52k3}, {c2p52k4w, c2p52c, c2p52k4}, {c2p52k5w, c2p52c, c2p52k5}, {c2p52k6w, c2p52c, c2p52k6}, {c2p52k7w, c2p52c, c2p52k7}, {c2p52k8w, c2p52c, c2p52k8}, {c2p52k9w, c2p52c, c2p52k9}, {c2p52k10w, c2p52c, c2p52k10}, {c2p52k11w, c2p52c, c2p52k11}, {c2p52k12w, c2p52c, c2p52k12}, {c2p52k13w, c2p52c, c2p52k13}, {c2p52k14w, c2p52c, c2p52k14}};
// chip 2, words 307 to 312
void c2p53k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[85], c.coefficient[307]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[308]) >> 15));
  const i32 s3 = sat(v0); c.eramWrite = s3;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p53k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x492055, 0, 0, 0x783, 0, 0};
void c2p53k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[307]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[308]) >> 15));
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[302]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p53k1w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0, 0, 0x783, 0, 0};
void c2p53k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[307]) >> 15));
  const i32 v1 = wr(mul(m[110], c.coefficient[308]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[302]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p53k2w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306e, 0, 0, 0, 0};
void c2p53k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[307]) >> 15));
  const i32 v1 = wr(mul(m[110], c.coefficient[308]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[302]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p53k3w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306e, 0, 0, 0x8b, 0};
void c2p53k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[307]) >> 15));
  const i32 v1 = wr(mul(m[110], c.coefficient[308]) >> 14);
  c.eramData = c.eramWrite;
  const i32 s4 = sat(v1); c.eramWrite = s4;
  e[(c.eramAt + c.address[302]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p53k4w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306e, 0, 0, 0x78b, 0};
void c2p53k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[307]) >> 15));
  const i32 v1 = wr(mul(m[110], c.coefficient[308]) >> 14);
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[302]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p53k5w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306e, 0, 0x783, 0, 0};
void c2p53k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(mul(m[0], c.coefficient[307]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[308]) >> 15));
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  c.tapLatch = c.tap; e[(c.eramAt + c.address[302]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p53k6w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0x492000, 0, 0, 0x783, 0, 0};
void c2p53k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(mul(m[85], c.coefficient[307]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[308]) >> 15));
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  c.tapLatch = c.tap; e[(c.eramAt + c.address[302]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p53k7w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0x492055, 0, 0, 0x783, 0, 0};
void c2p53k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[307]) >> 15));
  const i32 v1 = wr(mul(m[110], c.coefficient[308]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[301]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(v1); c.eramWrite = s4;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p53k8w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0, 0x49306e, 0, 0, 0x78b, 0};
void c2p53k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[85], c.coefficient[307]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[308]) >> 15));
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[301]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(b0); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p53k9w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492055, 0, 0, 0, 0x78b, 0};
void c2p53k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[85], c.coefficient[307]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[308]) >> 15));
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[301]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(b0); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p53k10w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492055, 0, 0, 0x83, 0x78b, 0};
void c2p53k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[85], c.coefficient[307]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[308]) >> 15));
  c.eramData = c.eramWrite;
  const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[301]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p53k11w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492055, 0, 0, 0x783, 0, 0};
void c2p53k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[85], c.coefficient[307]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[308]) >> 15));
  c.eramData = c.eramWrite;
  const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[301]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(b0); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p53k12w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492055, 0, 0, 0x783, 0x78b, 0};
void c2p53k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[85], c.coefficient[307]) >> 14);
  const i32 v1 = wr(mul(m[110], c.coefficient[308]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[301]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(v1); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p53k13w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492055, 0x49306e, 0, 0, 0x78b, 0};
void c2p53k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[307]) >> 15));
  const i32 v1 = wr(mul(m[110], c.coefficient[308]) >> 14);
  c.eramData = c.eramWrite;
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[301]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(v1); c.eramWrite = s4;
  e[(c.eramAt + c.address[302]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p53k14w[] = {0, 0, 0, 0, 0x480000, 0x480000, 0, 0, 0, 0, 0, 0x49306e, 0, 0, 0x78b, 0};
const i16 c2p53c[] = {0, 0, 0, 0, 0, 0};
const u32 c2p53f[] = {0x3};
const CspKind c2p53[] = {{c2p53k0w, c2p53c, c2p53k0}, {c2p53k1w, c2p53c, c2p53k1}, {c2p53k2w, c2p53c, c2p53k2}, {c2p53k3w, c2p53c, c2p53k3}, {c2p53k4w, c2p53c, c2p53k4}, {c2p53k5w, c2p53c, c2p53k5}, {c2p53k6w, c2p53c, c2p53k6}, {c2p53k7w, c2p53c, c2p53k7}, {c2p53k8w, c2p53c, c2p53k8}, {c2p53k9w, c2p53c, c2p53k9}, {c2p53k10w, c2p53c, c2p53k10}, {c2p53k11w, c2p53c, c2p53k11}, {c2p53k12w, c2p53c, c2p53k12}, {c2p53k13w, c2p53c, c2p53k13}, {c2p53k14w, c2p53c, c2p53k14}};
// chip 2, words 313 to 318
void c2p54k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[86], c.coefficient[313]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[314]) >> 15));
  const i32 s3 = sat(v0); c.eramWrite = s3;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p54k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x492056, 0, 0, 0x783, 0, 0};
void c2p54k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[313]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[314]) >> 15));
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[308]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p54k1w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0, 0, 0x783, 0, 0};
void c2p54k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[313]) >> 15));
  const i32 v1 = wr(mul(m[111], c.coefficient[314]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[308]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p54k2w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306f, 0, 0, 0, 0};
void c2p54k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[313]) >> 15));
  const i32 v1 = wr(mul(m[111], c.coefficient[314]) >> 14);
  c.eramData = c.eramWrite;
  const i32 s4 = sat(v1); c.eramWrite = s4;
  e[(c.eramAt + c.address[308]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p54k3w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306f, 0, 0, 0x78b, 0};
void c2p54k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[313]) >> 15));
  const i32 v1 = wr(mul(m[111], c.coefficient[314]) >> 14);
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[308]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p54k4w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x49306f, 0, 0x783, 0, 0};
void c2p54k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[313]) >> 14));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[314]) >> 15));
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  c.tapLatch = c.tap; e[(c.eramAt + c.address[308]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p54k5w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0x490000, 0, 0, 0x783, 0, 0};
void c2p54k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(mul(m[86], c.coefficient[313]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[314]) >> 15));
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  c.tapLatch = c.tap; e[(c.eramAt + c.address[308]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p54k6w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0x492056, 0, 0, 0x783, 0, 0};
void c2p54k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[313]) >> 15));
  const i32 v1 = wr(mul(m[111], c.coefficient[314]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[307]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(v1); c.eramWrite = s4;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p54k7w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0, 0x49306f, 0, 0, 0x78b, 0};
void c2p54k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[86], c.coefficient[313]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[314]) >> 15));
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[307]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(b0); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p54k8w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492056, 0, 0, 0, 0x78b, 0};
void c2p54k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[86], c.coefficient[313]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[314]) >> 15));
  c.eramData = c.eramWrite;
  const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[307]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p54k9w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492056, 0, 0, 0x783, 0, 0};
void c2p54k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[86], c.coefficient[313]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[314]) >> 15));
  c.eramData = c.eramWrite;
  const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[307]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p54k10w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492056, 0, 0, 0x783, 0x700, 0};
void c2p54k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[86], c.coefficient[313]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[314]) >> 15));
  c.eramData = c.eramWrite;
  const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[307]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(b0); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p54k11w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492056, 0, 0, 0x783, 0x78b, 0};
void c2p54k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[86], c.coefficient[313]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[314]) >> 14));
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[307]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(b0); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p54k12w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492056, 0x490000, 0, 0, 0x78b, 0};
void c2p54k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[86], c.coefficient[313]) >> 14);
  const i32 v1 = wr(mul(m[0], c.coefficient[314]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[307]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(v1); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p54k13w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492056, 0x493000, 0, 0, 0x78b, 0};
void c2p54k14(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[86], c.coefficient[313]) >> 14);
  const i32 v1 = wr(mul(m[111], c.coefficient[314]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[307]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(v1); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p54k14w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492056, 0x49306f, 0, 0, 0x78b, 0};
void c2p54k15(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[313]) >> 15));
  const i32 v1 = wr(mul(m[111], c.coefficient[314]) >> 14);
  c.eramData = c.eramWrite;
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[307]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(v1); c.eramWrite = s4;
  e[(c.eramAt + c.address[308]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p54k15w[] = {0, 0, 0, 0, 0x480000, 0x480000, 0, 0, 0, 0, 0, 0x49306f, 0, 0, 0x78b, 0};
const i16 c2p54c[] = {0, 0, 0, 0, 0, 0};
const u32 c2p54f[] = {0x3};
const CspKind c2p54[] = {{c2p54k0w, c2p54c, c2p54k0}, {c2p54k1w, c2p54c, c2p54k1}, {c2p54k2w, c2p54c, c2p54k2}, {c2p54k3w, c2p54c, c2p54k3}, {c2p54k4w, c2p54c, c2p54k4}, {c2p54k5w, c2p54c, c2p54k5}, {c2p54k6w, c2p54c, c2p54k6}, {c2p54k7w, c2p54c, c2p54k7}, {c2p54k8w, c2p54c, c2p54k8}, {c2p54k9w, c2p54c, c2p54k9}, {c2p54k10w, c2p54c, c2p54k10}, {c2p54k11w, c2p54c, c2p54k11}, {c2p54k12w, c2p54c, c2p54k12}, {c2p54k13w, c2p54c, c2p54k13}, {c2p54k14w, c2p54c, c2p54k14}, {c2p54k15w, c2p54c, c2p54k15}};
// chip 2, words 319 to 324
void c2p55k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[87], c.coefficient[319]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[320]) >> 15));
  const i32 s3 = sat(v0); c.eramWrite = s3;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p55k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x492057, 0, 0, 0x783, 0, 0};
void c2p55k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[319]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[320]) >> 15));
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[314]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p55k1w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0, 0, 0x783, 0, 0};
void c2p55k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[319]) >> 15));
  const i32 v1 = wr(mul(m[112], c.coefficient[320]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[314]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p55k2w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x493070, 0, 0, 0, 0};
void c2p55k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[319]) >> 15));
  const i32 v1 = wr(mul(m[112], c.coefficient[320]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[314]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p55k3w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x493070, 0, 0, 0x8b, 0};
void c2p55k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[319]) >> 15));
  const i32 v1 = wr(mul(m[112], c.coefficient[320]) >> 14);
  c.eramData = c.eramWrite;
  const i32 s4 = sat(v1); c.eramWrite = s4;
  e[(c.eramAt + c.address[314]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p55k4w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x493070, 0, 0, 0x78b, 0};
void c2p55k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[319]) >> 15));
  const i32 v1 = wr(mul(m[112], c.coefficient[320]) >> 14);
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[314]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p55k5w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x493070, 0, 0x783, 0, 0};
void c2p55k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(mul(m[87], c.coefficient[319]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[320]) >> 15));
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  c.tapLatch = c.tap; e[(c.eramAt + c.address[314]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p55k6w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0x492057, 0, 0, 0x783, 0, 0};
void c2p55k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[319]) >> 15));
  const i32 v1 = wr(mul(m[112], c.coefficient[320]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[313]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(v1); c.eramWrite = s4;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p55k7w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0, 0x493070, 0, 0, 0x78b, 0};
void c2p55k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[87], c.coefficient[319]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[320]) >> 15));
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[313]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(b0); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p55k8w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492057, 0, 0, 0, 0x78b, 0};
void c2p55k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[87], c.coefficient[319]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[320]) >> 15));
  c.eramData = c.eramWrite;
  const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[313]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p55k9w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492057, 0, 0, 0x783, 0, 0};
void c2p55k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[87], c.coefficient[319]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[320]) >> 15));
  c.eramData = c.eramWrite;
  const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[313]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(b0); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p55k10w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492057, 0, 0, 0x783, 0x78b, 0};
void c2p55k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[87], c.coefficient[319]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[320]) >> 14));
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[313]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(b0); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p55k11w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492057, 0x490000, 0, 0, 0x78b, 0};
void c2p55k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[87], c.coefficient[319]) >> 14);
  const i32 v1 = wr(mul(m[112], c.coefficient[320]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[313]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(v1); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p55k12w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492057, 0x493070, 0, 0, 0x78b, 0};
void c2p55k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[319]) >> 15));
  const i32 v1 = wr(mul(m[112], c.coefficient[320]) >> 14);
  c.eramData = c.eramWrite;
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[313]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(v1); c.eramWrite = s4;
  e[(c.eramAt + c.address[314]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p55k13w[] = {0, 0, 0, 0, 0x480000, 0x480000, 0, 0, 0, 0, 0, 0x493070, 0, 0, 0x78b, 0};
const i16 c2p55c[] = {0, 0, 0, 0, 0, 0};
const u32 c2p55f[] = {0x3};
const CspKind c2p55[] = {{c2p55k0w, c2p55c, c2p55k0}, {c2p55k1w, c2p55c, c2p55k1}, {c2p55k2w, c2p55c, c2p55k2}, {c2p55k3w, c2p55c, c2p55k3}, {c2p55k4w, c2p55c, c2p55k4}, {c2p55k5w, c2p55c, c2p55k5}, {c2p55k6w, c2p55c, c2p55k6}, {c2p55k7w, c2p55c, c2p55k7}, {c2p55k8w, c2p55c, c2p55k8}, {c2p55k9w, c2p55c, c2p55k9}, {c2p55k10w, c2p55c, c2p55k10}, {c2p55k11w, c2p55c, c2p55k11}, {c2p55k12w, c2p55c, c2p55k12}, {c2p55k13w, c2p55c, c2p55k13}};
// chip 2, words 325 to 330
void c2p56k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[88], c.coefficient[325]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[326]) >> 15));
  const i32 s3 = sat(v0); c.eramWrite = s3;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p56k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x492058, 0, 0, 0x783, 0, 0};
void c2p56k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[325]) >> 15));
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[326]) >> 15));
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[320]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p56k1w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0, 0, 0x783, 0, 0};
void c2p56k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[325]) >> 15));
  const i32 v1 = wr(mul(m[113], c.coefficient[326]) >> 15);
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[320]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p56k2w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x3071, 0, 0x783, 0, 0};
void c2p56k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[325]) >> 15));
  const i32 v1 = wr(mul(m[113], c.coefficient[326]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[320]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p56k3w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x493071, 0, 0, 0, 0};
void c2p56k4(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[325]) >> 15));
  const i32 v1 = wr(mul(m[113], c.coefficient[326]) >> 14);
  c.eramData = c.eramWrite;
  const i32 s4 = sat(v1); c.eramWrite = s4;
  e[(c.eramAt + c.address[320]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p56k4w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x493071, 0, 0, 0x78b, 0};
void c2p56k5(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[325]) >> 15));
  const i32 v1 = wr(mul(m[113], c.coefficient[326]) >> 14);
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[320]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p56k5w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x493071, 0, 0x783, 0, 0};
void c2p56k6(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(mul(m[88], c.coefficient[325]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[326]) >> 15));
  c.eramData = c.eramWrite; const i32 s3 = sat(v0); c.eramWrite = s3;
  c.tapLatch = c.tap; e[(c.eramAt + c.address[320]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p56k6w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0x492058, 0, 0, 0x783, 0, 0};
void c2p56k7(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[325]) >> 15));
  const i32 v1 = wr(mul(m[113], c.coefficient[326]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[319]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(v1); c.eramWrite = s4;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p56k7w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0, 0x493071, 0, 0, 0x78b, 0};
void c2p56k8(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[88], c.coefficient[325]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[326]) >> 15));
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[319]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(b0); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p56k8w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492058, 0, 0, 0, 0x78b, 0};
void c2p56k9(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[88], c.coefficient[325]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[326]) >> 15));
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[319]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(b0); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p56k9w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492058, 0, 0, 0x83, 0x78b, 0};
void c2p56k10(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[88], c.coefficient[325]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[326]) >> 15));
  c.eramData = c.eramWrite;
  const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[319]) & mask] = c.eramData & c.wordMask;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p56k10w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492058, 0, 0, 0x783, 0, 0};
void c2p56k11(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[88], c.coefficient[325]) >> 14);
  const i32 v1 = wr(v0 + (mul(m[0], c.coefficient[326]) >> 15));
  c.eramData = c.eramWrite;
  const i32 s3 = sat(v0); c.eramWrite = s3;
  e[(c.eramAt + c.address[319]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(b0); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v1; c.hist[0][1] = v1; c.hist[0][2] = v1; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p56k11w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492058, 0, 0, 0x783, 0x78b, 0};
void c2p56k12(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(m[88], c.coefficient[325]) >> 14);
  const i32 v1 = wr(mul(m[113], c.coefficient[326]) >> 14);
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[319]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(v1); c.eramWrite = s4;
  c.tapLatch = c.tap;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p56k12w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x492058, 0x493071, 0, 0, 0x78b, 0};
void c2p56k13(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap; const i32 v0 = wr(a0 + (mul(m[0], c.coefficient[325]) >> 15));
  const i32 v1 = wr(mul(m[113], c.coefficient[326]) >> 14);
  c.eramData = c.eramWrite;
  c.eramData = c.eramWrite;
  e[(c.eramAt + c.address[319]) & mask] = c.eramData & c.wordMask; const i32 s4 = sat(v1); c.eramWrite = s4;
  e[(c.eramAt + c.address[320]) & mask] = c.eramData & c.wordMask;
  c.hist[0][0] = v0; c.hist[0][1] = v0; c.hist[0][2] = v0; c.hist[1][0] = v1; c.hist[1][1] = v1; c.hist[1][2] = v1;
}
const u32 c2p56k13w[] = {0, 0, 0, 0, 0x480000, 0x480000, 0, 0, 0, 0, 0, 0x493071, 0, 0, 0x78b, 0};
const i16 c2p56c[] = {0, 0, 0, 0, 0, 0};
const u32 c2p56f[] = {0x3};
const CspKind c2p56[] = {{c2p56k0w, c2p56c, c2p56k0}, {c2p56k1w, c2p56c, c2p56k1}, {c2p56k2w, c2p56c, c2p56k2}, {c2p56k3w, c2p56c, c2p56k3}, {c2p56k4w, c2p56c, c2p56k4}, {c2p56k5w, c2p56c, c2p56k5}, {c2p56k6w, c2p56c, c2p56k6}, {c2p56k7w, c2p56c, c2p56k7}, {c2p56k8w, c2p56c, c2p56k8}, {c2p56k9w, c2p56c, c2p56k9}, {c2p56k10w, c2p56c, c2p56k10}, {c2p56k11w, c2p56c, c2p56k11}, {c2p56k12w, c2p56c, c2p56k12}, {c2p56k13w, c2p56c, c2p56k13}};
// chip 2, words 331 to 336
void c2p57k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v1 = wr(mul(m[81], c.coefficient[332]) >> 15);
  const i32 v3 = wr(mul(m[82], c.coefficient[334]) >> 15);
  const i32 s4 = m[81] = sat(v1); const i32 v4 = wr(mul(s4, 16384) >> 14);
  const i32 v5 = wr(v4 + (mul(m[5], 16384) >> 14));
  c.hist[0][0] = v5; c.hist[0][1] = v4; c.hist[0][2] = v3; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p57k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x2051, 0, 0x2052, 0x12c51, 0x10005};
void c2p57k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 v1 = wr(mul(m[81], c.coefficient[332]) >> 15);
  c.eramData = c.eramWrite; const i32 v3 = wr(mul(m[82], c.coefficient[334]) >> 15);
  const i32 s4 = m[81] = sat(v1); const i32 v4 = wr(mul(s4, 16384) >> 14);
  e[(c.eramAt + c.address[326]) & mask] = c.eramData & c.wordMask; const i32 v5 = wr(v4 + (mul(m[5], 16384) >> 14));
  c.hist[0][0] = v5; c.hist[0][1] = v4; c.hist[0][2] = v3; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p57k1w[] = {0, 0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0x2051, 0, 0x2052, 0x12c51, 0x10005};
void c2p57k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v1 = wr(mul(m[81], c.coefficient[332]) >> 15);
  c.eramData = c.eramWrite;
  const i32 v3 = wr(mul(m[82], c.coefficient[334]) >> 15);
  e[(c.eramAt + c.address[325]) & mask] = c.eramData & c.wordMask; const i32 s4 = m[81] = sat(v1); const i32 v4 = wr(mul(s4, 16384) >> 14);
  const i32 v5 = wr(v4 + (mul(m[5], 16384) >> 14));
  c.hist[0][0] = v5; c.hist[0][1] = v4; c.hist[0][2] = v3; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p57k2w[] = {0, 0, 0, 0, 0x480000, 0, 0, 0, 0, 0, 0, 0x2051, 0, 0x2052, 0x12c51, 0x10005};
void c2p57k3(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.tapLatch = c.tap;
  const i32 v1 = wr(mul(m[81], c.coefficient[332]) >> 15);
  c.eramData = c.eramWrite;
  c.eramData = c.eramWrite; const i32 v3 = wr(mul(m[82], c.coefficient[334]) >> 15);
  e[(c.eramAt + c.address[325]) & mask] = c.eramData & c.wordMask; const i32 s4 = m[81] = sat(v1); const i32 v4 = wr(mul(s4, 16384) >> 14);
  e[(c.eramAt + c.address[326]) & mask] = c.eramData & c.wordMask; const i32 v5 = wr(v4 + (mul(m[5], 16384) >> 14));
  c.hist[0][0] = v5; c.hist[0][1] = v4; c.hist[0][2] = v3; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p57k3w[] = {0, 0, 0, 0, 0x480000, 0x480000, 0, 0, 0, 0, 0, 0x2051, 0, 0x2052, 0x12c51, 0x10005};
const i16 c2p57c[] = {0, 0, 0, 0, 16384, 16384};
const u32 c2p57f[] = {0xa};
const CspKind c2p57[] = {{c2p57k0w, c2p57c, c2p57k0}, {c2p57k1w, c2p57c, c2p57k1}, {c2p57k2w, c2p57c, c2p57k2}, {c2p57k3w, c2p57c, c2p57k3}};
// chip 2, words 337 to 347
void c2p58k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[82] = sat(a2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  const i32 v1 = wr(v0 + (mul(m[6], 16384) >> 14));
  const i32 s2 = m[5] = sat(a0);
  const i32 s4 = m[6] = sat(v1);
  const i32 v5 = wr(mul(m[80], c.coefficient[342]) >> 15);
  const i32 v6 = wr(v5 + (mul(m[81], 16384) >> 15));
  const i32 v7 = wr(v6 + (mul(m[82], 16384) >> 15));
  const i32 s10 = m[15] = sat(v7);
  c.hist[0][0] = v7; c.hist[0][1] = v7; c.hist[0][2] = v7; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p58k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c52, 0x10006, 0xc05, 0, 0xc06, 0x2050, 0x51, 0x52, 0, 0, 0xc0f};
void c2p58k1(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[82] = sat(a2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  const i32 v1 = wr(v0 + (mul(m[6], 16384) >> 14));
  const i32 s2 = m[5] = sat(a0);
  const i32 s4 = m[6] = sat(v1);
  const i32 v5 = wr(mul(m[80], c.coefficient[342]) >> 15);
  const i32 v6 = wr(v5 + (mul(m[81], 16384) >> 15));
  const i32 v7 = wr(v6 + (mul(m[82], 16384) >> 15));
  const i32 s10 = m[16] = sat(v7);
  c.hist[0][0] = v7; c.hist[0][1] = v7; c.hist[0][2] = v7; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p58k1w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c52, 0x10006, 0xc05, 0, 0xc06, 0x2050, 0x51, 0x52, 0, 0, 0xc10};
void c2p58k2(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s0 = m[82] = sat(a2); const i32 v0 = wr(mul(s0, 16384) >> 14);
  const i32 v1 = wr(v0 + (mul(m[6], 16384) >> 14));
  const i32 s2 = m[5] = sat(a0);
  const i32 s4 = m[6] = sat(v1);
  const i32 v5 = wr(mul(m[80], c.coefficient[342]) >> 15);
  const i32 v6 = wr(v5 + (mul(m[81], 16384) >> 15));
  const i32 v7 = wr(v6 + (mul(m[82], 16384) >> 15));
  const i32 s10 = m[18] = sat(v7);
  c.hist[0][0] = v7; c.hist[0][1] = v7; c.hist[0][2] = v7; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p58k2w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12c52, 0x10006, 0xc05, 0, 0xc06, 0x2050, 0x51, 0x52, 0, 0, 0xc12};
const i16 c2p58c[] = {16384, 16384, 0, 0, 0, 0, 16384, 16384, 0, 0, 0};
const u32 c2p58f[] = {0x20};
const CspKind c2p58[] = {{c2p58k0w, c2p58c, c2p58k0}, {c2p58k1w, c2p58c, c2p58k1}, {c2p58k2w, c2p58c, c2p58k2}};
// chip 2, words 348 to 395
void c2p59k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 v0 = wr(mul(0x400000, 32767) >> 14);
  const i32 s3 = m[0] = sat(v0); const i32 v3 = wr(mul(s3, 23) >> 15);
  const i32 v4 = wr(v3 + (mul(m[75], 32745) >> 15));
  const i32 s7 = m[74] = sat(v4);
  const i32 s8 = sat(v4); c.multiplier[0] = s8;
  const i32 v9 = wr(mul(m[5], (c.multiplier[0] >> 8)) >> 15);
  const i32 v10 = wr(mul(m[6], (c.multiplier[0] >> 8)) >> 15);
  const i32 s12 = m[5] = sat(v9);
  const i32 s13 = m[6] = sat(v10);
  const i32 v14 = wr(mul(m[5], c.coefficient[362]) >> 15);
  const i32 v15 = wr(v14 + (mul(m[3], c.coefficient[363]) >> 15));
  const i32 v16 = wr(mul(m[6], c.coefficient[364]) >> 15);
  const i32 v17 = wr(v16 + (mul(m[4], c.coefficient[365]) >> 15));
  const i32 s18 = m[5] = sat(v15);
  const i32 s20 = m[6] = sat(v17);
  const i32 v21 = wr(mul(m[5], 16384) >> 14);
  const i32 v22 = wr(mul(m[6], 16384) >> 14);
  const i32 s24 = m[50] = sat(v21); const i32 v24 = wr(mul(s24, 16384) >> 14);
  const i32 v25 = wr(v24 + (mul(m[51], -30801) >> 15));
  const i32 v26 = wr(v25 + (mul(m[53], 30801) >> 15));
  const i32 s27 = m[60] = sat(v22); const i32 v27 = wr(mul(s27, 16384) >> 14);
  const i32 v28 = wr(v27 + (mul(m[61], -30801) >> 15));
  const i32 v29 = wr(v28 + (mul(m[63], 30801) >> 15));
  const i32 s30 = m[52] = sat(v26); const i32 v30 = wr(mul(s30, 16384) >> 14);
  const i32 v31 = wr(v30 + (mul(m[53], -9025) >> 14));
  const i32 v32 = wr(v31 + (mul(m[55], 18049) >> 15));
  const i32 s33 = m[62] = sat(v29); const i32 v33 = wr(mul(s33, 16384) >> 14);
  const i32 v34 = wr(v33 + (mul(m[63], -9025) >> 14));
  const i32 v35 = wr(v34 + (mul(m[65], 18049) >> 15));
  const i32 s36 = m[54] = sat(v32);
  const i32 v37 = 0;
  const i32 v38 = wr(v37 + (mul(m[59], 16384) >> 14));
  const i32 s39 = m[64] = sat(v35);
  const i32 v40 = 0;
  const i32 s42 = m[58] = sat(v38); const i32 v42 = wr(mul(s42, 16384) >> 14);
  const i32 s46 = m[68] = sat(v40); const i32 v46 = wr(mul(s46, 16384) >> 14);
  c.hist[0][0] = v42; c.hist[0][1] = v42; c.hist[0][2] = v42; c.hist[1][0] = v46; c.hist[1][1] = v46; c.hist[1][2] = v40;
}
const u32 c2p59k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x12002, 0, 0, 0x2c00, 0x4b, 0, 0, 0xc4a, 0x786, 0xc005, 0xc006, 0, 0xc05, 0xc06, 0x2005, 0x3, 0x2006, 0x4, 0xc05, 0, 0xc06, 0x12005, 0x13006, 0, 0x12c32, 0x33, 0x35, 0x13e3c, 0x103d, 0x103f, 0x12c34, 0x10035, 0x37, 0x13e3e, 0x1103f, 0x1041, 0xc36, 0x2039, 0x1003b, 0xe40, 0x3043, 0x11045, 0x12c3a, 0x36, 0x37, 0x39, 0x13e44, 0x1040};
const i16 c2p59c[] = {32767, 0, 0, 23, 32745, 0, 0, 0, 0, 6, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 16384, 16384, 0, 16384, -30801, 30801, 16384, -30801, 30801, 16384, -9025, 18049, 16384, -9025, 18049, 0, 0, 16384, 0, 0, 0, 16384, 0, 0, 0, 16384, 0};
const u32 c2p59f[] = {0x3c000, 0x0};
const CspKind c2p59[] = {{c2p59k0w, c2p59c, c2p59k0}};
// chip 2, words 396 to 486
void c2p60k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  const i32 s2 = m[0] = sat(a0); const i32 v2 = wr(mul(s2, 2332) >> 14);
  const i32 v3 = wr(v2 + (mul(m[57], 16384) >> 14));
  const i32 s4 = m[0] = sat(b0); const i32 v4 = wr(mul(s4, 2332) >> 14);
  const i32 s6 = m[56] = sat(v3); const i32 v6 = 0;
  const i32 v7 = wr(v6 + (mul(m[54], 32767) >> 15));
  const i32 s8 = m[66] = sat(v4); const i32 v8 = 0;
  const i32 v9 = wr(v8 + (mul(m[64], 32767) >> 15));
  const i32 s10 = m[5] = sat(v7);
  const i32 s12 = m[6] = sat(v9);
  const i32 v13 = wr(mul(m[5], c.faderFactor) >> 15);
  const i32 s16 = sat(v13); c.serialOut[4] = s16;
  const i32 v17 = wr(mul(m[6], c.faderFactor) >> 15);
  const i32 s20 = sat(v17); c.serialOut[7] = s20;
  const i32 v21 = 0;
  const i32 s24 = sat(v21); c.serialOut[18] = s24;
  const i32 v25 = 0;
  const i32 s28 = sat(v25); c.serialOut[21] = s28;
  const i32 v29 = 0;
  const i32 s32 = sat(v29); c.serialOut[24] = s32;
  const i32 v33 = 0;
  const i32 s36 = sat(v33); c.serialOut[27] = s36;
  const i32 v37 = 0;
  const i32 s40 = sat(v37); c.serialOut[30] = s40;
  const i32 v41 = 0;
  const i32 s44 = sat(v41); c.serialOut[1] = s44;
  const i32 v45 = 0;
  const i32 s48 = m[3] = sat(v45);
  const i32 s49 = m[4] = sat(v45);
  const i32 s50 = m[5] = sat(v45);
  const i32 s51 = m[6] = sat(v45);
  const i32 s52 = m[13] = sat(v45);
  const i32 s53 = m[15] = sat(v45);
  c.hist[0][0] = v45; c.hist[0][1] = v45; c.hist[0][2] = v45; c.hist[1][0] = v9; c.hist[1][1] = v9; c.hist[1][2] = v9;
}
const u32 c2p60k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x1041, 0x1043, 0x12c00, 0x10039, 0x13e00, 0x11043, 0x2c38, 0x36, 0x3e42, 0x1040, 0xc05, 0, 0xe06, 0xc005, 0, 0, 0x7b4, 0xc006, 0, 0, 0x7b7, 0x2000, 0, 0, 0x7c2, 0x2000, 0, 0, 0x7c5, 0x2000, 0, 0, 0x7c8, 0x2000, 0, 0, 0x7cb, 0x2000, 0, 0, 0x7ce, 0x2000, 0, 0, 0x407b1, 0x42000, 0, 0, 0xc03, 0xc04, 0xc05, 0xc06, 0xc0d, 0xc0f, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0};
const i16 c2p60c[] = {0, 0, 2332, 16384, 2332, 0, 0, 32767, 0, 32767, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
const u32 c2p60f[] = {0x0, 0x0, 0x0};
const CspKind c2p60[] = {{c2p60k0w, c2p60c, c2p60k0}};
// chip 2, words 487 to 577
void c2p61k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p61k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0};
const i16 c2p61c[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
const u32 c2p61f[] = {0x0, 0x0, 0x0};
const CspKind c2p61[] = {{c2p61k0w, c2p61c, c2p61k0}};
// chip 2, words 578 to 671
void c2p62k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p62k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
const i16 c2p62c[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
const u32 c2p62f[] = {0x0, 0x0, 0x0};
const CspKind c2p62[] = {{c2p62k0w, c2p62c, c2p62k0}};
// chip 2, words 672 to 767
void c2p63k0(Csp &c) {
  i32 *const m = &c.iram[c.at], *const e = c.eram.data(); const u32 mask = u32(c.eram.size() - 1); (void)m; (void)e; (void)mask;
  const i32 a0 = c.hist[0][0], a1 = c.hist[0][1], a2 = c.hist[0][2], b0 = c.hist[1][0], b1 = c.hist[1][1], b2 = c.hist[1][2]; (void)a0; (void)a1; (void)a2; (void)b0; (void)b1; (void)b2;
  c.hist[0][1] = a0; c.hist[0][2] = a0; c.hist[1][1] = b0; c.hist[1][2] = b0;
}
const u32 c2p63k0w[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x40000, 0, 0, 0, 0, 0, 0, 0};
const i16 c2p63c[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
const u32 c2p63f[] = {0x0, 0x0, 0x0};
const CspKind c2p63[] = {{c2p63k0w, c2p63c, c2p63k0}};
const CspPart parts2[] = {{0, 28, 1, c2p0, c2p0f}, {28, 29, 3, c2p1, c2p1f}, {29, 89, 1, c2p2, c2p2f}, {89, 90, 3, c2p3, c2p3f}, {90, 125, 1, c2p4, c2p4f}, {125, 126, 3, c2p5, c2p5f}, {126, 141, 1, c2p6, c2p6f}, {141, 145, 7, c2p7, c2p7f}, {145, 148, 10, c2p8, c2p8f}, {148, 153, 10, c2p9, c2p9f}, {153, 156, 16, c2p10, c2p10f}, {156, 159, 19, c2p11, c2p11f}, {159, 162, 16, c2p12, c2p12f}, {162, 165, 16, c2p13, c2p13f}, {165, 168, 17, c2p14, c2p14f}, {168, 171, 18, c2p15, c2p15f}, {171, 174, 16, c2p16, c2p16f}, {174, 177, 17, c2p17, c2p17f}, {177, 180, 16, c2p18, c2p18f}, {180, 183, 16, c2p19, c2p19f}, {183, 187, 15, c2p20, c2p20f}, {187, 190, 15, c2p21, c2p21f}, {190, 193, 17, c2p22, c2p22f}, {193, 196, 14, c2p23, c2p23f}, {196, 199, 16, c2p24, c2p24f}, {199, 202, 20, c2p25, c2p25f}, {202, 206, 16, c2p26, c2p26f}, {206, 209, 17, c2p27, c2p27f}, {209, 212, 15, c2p28, c2p28f}, {212, 216, 15, c2p29, c2p29f}, {216, 219, 16, c2p30, c2p30f}, {219, 222, 15, c2p31, c2p31f}, {222, 226, 17, c2p32, c2p32f}, {226, 229, 15, c2p33, c2p33f}, {229, 232, 16, c2p34, c2p34f}, {232, 236, 15, c2p35, c2p35f}, {236, 240, 14, c2p36, c2p36f}, {240, 243, 16, c2p37, c2p37f}, {243, 246, 17, c2p38, c2p38f}, {246, 249, 16, c2p39, c2p39f}, {249, 253, 14, c2p40, c2p40f}, {253, 256, 15, c2p41, c2p41f}, {256, 260, 14, c2p42, c2p42f}, {260, 264, 17, c2p43, c2p43f}, {264, 269, 14, c2p44, c2p44f}, {269, 272, 15, c2p45, c2p45f}, {272, 278, 10, c2p46, c2p46f}, {278, 284, 14, c2p47, c2p47f}, {284, 289, 15, c2p48, c2p48f}, {289, 295, 8, c2p49, c2p49f}, {295, 299, 11, c2p50, c2p50f}, {299, 302, 13, c2p51, c2p51f}, {302, 307, 15, c2p52, c2p52f}, {307, 313, 15, c2p53, c2p53f}, {313, 319, 16, c2p54, c2p54f}, {319, 325, 14, c2p55, c2p55f}, {325, 331, 14, c2p56, c2p56f}, {331, 337, 4, c2p57, c2p57f}, {337, 348, 3, c2p58, c2p58f}, {348, 396, 1, c2p59, c2p59f}, {396, 487, 1, c2p60, c2p60f}, {487, 578, 1, c2p61, c2p61f}, {578, 672, 1, c2p62, c2p62f}, {672, 768, 1, c2p63, c2p63f}};
}
const CspParts cspParts[2] = {{45, parts1}, {64, parts2}};
}
