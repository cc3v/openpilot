#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_6914093874610791025) {
   out_6914093874610791025[0] = delta_x[0] + nom_x[0];
   out_6914093874610791025[1] = delta_x[1] + nom_x[1];
   out_6914093874610791025[2] = delta_x[2] + nom_x[2];
   out_6914093874610791025[3] = delta_x[3] + nom_x[3];
   out_6914093874610791025[4] = delta_x[4] + nom_x[4];
   out_6914093874610791025[5] = delta_x[5] + nom_x[5];
   out_6914093874610791025[6] = delta_x[6] + nom_x[6];
   out_6914093874610791025[7] = delta_x[7] + nom_x[7];
   out_6914093874610791025[8] = delta_x[8] + nom_x[8];
   out_6914093874610791025[9] = delta_x[9] + nom_x[9];
   out_6914093874610791025[10] = delta_x[10] + nom_x[10];
   out_6914093874610791025[11] = delta_x[11] + nom_x[11];
   out_6914093874610791025[12] = delta_x[12] + nom_x[12];
   out_6914093874610791025[13] = delta_x[13] + nom_x[13];
   out_6914093874610791025[14] = delta_x[14] + nom_x[14];
   out_6914093874610791025[15] = delta_x[15] + nom_x[15];
   out_6914093874610791025[16] = delta_x[16] + nom_x[16];
   out_6914093874610791025[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1865911222208342411) {
   out_1865911222208342411[0] = -nom_x[0] + true_x[0];
   out_1865911222208342411[1] = -nom_x[1] + true_x[1];
   out_1865911222208342411[2] = -nom_x[2] + true_x[2];
   out_1865911222208342411[3] = -nom_x[3] + true_x[3];
   out_1865911222208342411[4] = -nom_x[4] + true_x[4];
   out_1865911222208342411[5] = -nom_x[5] + true_x[5];
   out_1865911222208342411[6] = -nom_x[6] + true_x[6];
   out_1865911222208342411[7] = -nom_x[7] + true_x[7];
   out_1865911222208342411[8] = -nom_x[8] + true_x[8];
   out_1865911222208342411[9] = -nom_x[9] + true_x[9];
   out_1865911222208342411[10] = -nom_x[10] + true_x[10];
   out_1865911222208342411[11] = -nom_x[11] + true_x[11];
   out_1865911222208342411[12] = -nom_x[12] + true_x[12];
   out_1865911222208342411[13] = -nom_x[13] + true_x[13];
   out_1865911222208342411[14] = -nom_x[14] + true_x[14];
   out_1865911222208342411[15] = -nom_x[15] + true_x[15];
   out_1865911222208342411[16] = -nom_x[16] + true_x[16];
   out_1865911222208342411[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4638829646570817692) {
   out_4638829646570817692[0] = 1.0;
   out_4638829646570817692[1] = 0.0;
   out_4638829646570817692[2] = 0.0;
   out_4638829646570817692[3] = 0.0;
   out_4638829646570817692[4] = 0.0;
   out_4638829646570817692[5] = 0.0;
   out_4638829646570817692[6] = 0.0;
   out_4638829646570817692[7] = 0.0;
   out_4638829646570817692[8] = 0.0;
   out_4638829646570817692[9] = 0.0;
   out_4638829646570817692[10] = 0.0;
   out_4638829646570817692[11] = 0.0;
   out_4638829646570817692[12] = 0.0;
   out_4638829646570817692[13] = 0.0;
   out_4638829646570817692[14] = 0.0;
   out_4638829646570817692[15] = 0.0;
   out_4638829646570817692[16] = 0.0;
   out_4638829646570817692[17] = 0.0;
   out_4638829646570817692[18] = 0.0;
   out_4638829646570817692[19] = 1.0;
   out_4638829646570817692[20] = 0.0;
   out_4638829646570817692[21] = 0.0;
   out_4638829646570817692[22] = 0.0;
   out_4638829646570817692[23] = 0.0;
   out_4638829646570817692[24] = 0.0;
   out_4638829646570817692[25] = 0.0;
   out_4638829646570817692[26] = 0.0;
   out_4638829646570817692[27] = 0.0;
   out_4638829646570817692[28] = 0.0;
   out_4638829646570817692[29] = 0.0;
   out_4638829646570817692[30] = 0.0;
   out_4638829646570817692[31] = 0.0;
   out_4638829646570817692[32] = 0.0;
   out_4638829646570817692[33] = 0.0;
   out_4638829646570817692[34] = 0.0;
   out_4638829646570817692[35] = 0.0;
   out_4638829646570817692[36] = 0.0;
   out_4638829646570817692[37] = 0.0;
   out_4638829646570817692[38] = 1.0;
   out_4638829646570817692[39] = 0.0;
   out_4638829646570817692[40] = 0.0;
   out_4638829646570817692[41] = 0.0;
   out_4638829646570817692[42] = 0.0;
   out_4638829646570817692[43] = 0.0;
   out_4638829646570817692[44] = 0.0;
   out_4638829646570817692[45] = 0.0;
   out_4638829646570817692[46] = 0.0;
   out_4638829646570817692[47] = 0.0;
   out_4638829646570817692[48] = 0.0;
   out_4638829646570817692[49] = 0.0;
   out_4638829646570817692[50] = 0.0;
   out_4638829646570817692[51] = 0.0;
   out_4638829646570817692[52] = 0.0;
   out_4638829646570817692[53] = 0.0;
   out_4638829646570817692[54] = 0.0;
   out_4638829646570817692[55] = 0.0;
   out_4638829646570817692[56] = 0.0;
   out_4638829646570817692[57] = 1.0;
   out_4638829646570817692[58] = 0.0;
   out_4638829646570817692[59] = 0.0;
   out_4638829646570817692[60] = 0.0;
   out_4638829646570817692[61] = 0.0;
   out_4638829646570817692[62] = 0.0;
   out_4638829646570817692[63] = 0.0;
   out_4638829646570817692[64] = 0.0;
   out_4638829646570817692[65] = 0.0;
   out_4638829646570817692[66] = 0.0;
   out_4638829646570817692[67] = 0.0;
   out_4638829646570817692[68] = 0.0;
   out_4638829646570817692[69] = 0.0;
   out_4638829646570817692[70] = 0.0;
   out_4638829646570817692[71] = 0.0;
   out_4638829646570817692[72] = 0.0;
   out_4638829646570817692[73] = 0.0;
   out_4638829646570817692[74] = 0.0;
   out_4638829646570817692[75] = 0.0;
   out_4638829646570817692[76] = 1.0;
   out_4638829646570817692[77] = 0.0;
   out_4638829646570817692[78] = 0.0;
   out_4638829646570817692[79] = 0.0;
   out_4638829646570817692[80] = 0.0;
   out_4638829646570817692[81] = 0.0;
   out_4638829646570817692[82] = 0.0;
   out_4638829646570817692[83] = 0.0;
   out_4638829646570817692[84] = 0.0;
   out_4638829646570817692[85] = 0.0;
   out_4638829646570817692[86] = 0.0;
   out_4638829646570817692[87] = 0.0;
   out_4638829646570817692[88] = 0.0;
   out_4638829646570817692[89] = 0.0;
   out_4638829646570817692[90] = 0.0;
   out_4638829646570817692[91] = 0.0;
   out_4638829646570817692[92] = 0.0;
   out_4638829646570817692[93] = 0.0;
   out_4638829646570817692[94] = 0.0;
   out_4638829646570817692[95] = 1.0;
   out_4638829646570817692[96] = 0.0;
   out_4638829646570817692[97] = 0.0;
   out_4638829646570817692[98] = 0.0;
   out_4638829646570817692[99] = 0.0;
   out_4638829646570817692[100] = 0.0;
   out_4638829646570817692[101] = 0.0;
   out_4638829646570817692[102] = 0.0;
   out_4638829646570817692[103] = 0.0;
   out_4638829646570817692[104] = 0.0;
   out_4638829646570817692[105] = 0.0;
   out_4638829646570817692[106] = 0.0;
   out_4638829646570817692[107] = 0.0;
   out_4638829646570817692[108] = 0.0;
   out_4638829646570817692[109] = 0.0;
   out_4638829646570817692[110] = 0.0;
   out_4638829646570817692[111] = 0.0;
   out_4638829646570817692[112] = 0.0;
   out_4638829646570817692[113] = 0.0;
   out_4638829646570817692[114] = 1.0;
   out_4638829646570817692[115] = 0.0;
   out_4638829646570817692[116] = 0.0;
   out_4638829646570817692[117] = 0.0;
   out_4638829646570817692[118] = 0.0;
   out_4638829646570817692[119] = 0.0;
   out_4638829646570817692[120] = 0.0;
   out_4638829646570817692[121] = 0.0;
   out_4638829646570817692[122] = 0.0;
   out_4638829646570817692[123] = 0.0;
   out_4638829646570817692[124] = 0.0;
   out_4638829646570817692[125] = 0.0;
   out_4638829646570817692[126] = 0.0;
   out_4638829646570817692[127] = 0.0;
   out_4638829646570817692[128] = 0.0;
   out_4638829646570817692[129] = 0.0;
   out_4638829646570817692[130] = 0.0;
   out_4638829646570817692[131] = 0.0;
   out_4638829646570817692[132] = 0.0;
   out_4638829646570817692[133] = 1.0;
   out_4638829646570817692[134] = 0.0;
   out_4638829646570817692[135] = 0.0;
   out_4638829646570817692[136] = 0.0;
   out_4638829646570817692[137] = 0.0;
   out_4638829646570817692[138] = 0.0;
   out_4638829646570817692[139] = 0.0;
   out_4638829646570817692[140] = 0.0;
   out_4638829646570817692[141] = 0.0;
   out_4638829646570817692[142] = 0.0;
   out_4638829646570817692[143] = 0.0;
   out_4638829646570817692[144] = 0.0;
   out_4638829646570817692[145] = 0.0;
   out_4638829646570817692[146] = 0.0;
   out_4638829646570817692[147] = 0.0;
   out_4638829646570817692[148] = 0.0;
   out_4638829646570817692[149] = 0.0;
   out_4638829646570817692[150] = 0.0;
   out_4638829646570817692[151] = 0.0;
   out_4638829646570817692[152] = 1.0;
   out_4638829646570817692[153] = 0.0;
   out_4638829646570817692[154] = 0.0;
   out_4638829646570817692[155] = 0.0;
   out_4638829646570817692[156] = 0.0;
   out_4638829646570817692[157] = 0.0;
   out_4638829646570817692[158] = 0.0;
   out_4638829646570817692[159] = 0.0;
   out_4638829646570817692[160] = 0.0;
   out_4638829646570817692[161] = 0.0;
   out_4638829646570817692[162] = 0.0;
   out_4638829646570817692[163] = 0.0;
   out_4638829646570817692[164] = 0.0;
   out_4638829646570817692[165] = 0.0;
   out_4638829646570817692[166] = 0.0;
   out_4638829646570817692[167] = 0.0;
   out_4638829646570817692[168] = 0.0;
   out_4638829646570817692[169] = 0.0;
   out_4638829646570817692[170] = 0.0;
   out_4638829646570817692[171] = 1.0;
   out_4638829646570817692[172] = 0.0;
   out_4638829646570817692[173] = 0.0;
   out_4638829646570817692[174] = 0.0;
   out_4638829646570817692[175] = 0.0;
   out_4638829646570817692[176] = 0.0;
   out_4638829646570817692[177] = 0.0;
   out_4638829646570817692[178] = 0.0;
   out_4638829646570817692[179] = 0.0;
   out_4638829646570817692[180] = 0.0;
   out_4638829646570817692[181] = 0.0;
   out_4638829646570817692[182] = 0.0;
   out_4638829646570817692[183] = 0.0;
   out_4638829646570817692[184] = 0.0;
   out_4638829646570817692[185] = 0.0;
   out_4638829646570817692[186] = 0.0;
   out_4638829646570817692[187] = 0.0;
   out_4638829646570817692[188] = 0.0;
   out_4638829646570817692[189] = 0.0;
   out_4638829646570817692[190] = 1.0;
   out_4638829646570817692[191] = 0.0;
   out_4638829646570817692[192] = 0.0;
   out_4638829646570817692[193] = 0.0;
   out_4638829646570817692[194] = 0.0;
   out_4638829646570817692[195] = 0.0;
   out_4638829646570817692[196] = 0.0;
   out_4638829646570817692[197] = 0.0;
   out_4638829646570817692[198] = 0.0;
   out_4638829646570817692[199] = 0.0;
   out_4638829646570817692[200] = 0.0;
   out_4638829646570817692[201] = 0.0;
   out_4638829646570817692[202] = 0.0;
   out_4638829646570817692[203] = 0.0;
   out_4638829646570817692[204] = 0.0;
   out_4638829646570817692[205] = 0.0;
   out_4638829646570817692[206] = 0.0;
   out_4638829646570817692[207] = 0.0;
   out_4638829646570817692[208] = 0.0;
   out_4638829646570817692[209] = 1.0;
   out_4638829646570817692[210] = 0.0;
   out_4638829646570817692[211] = 0.0;
   out_4638829646570817692[212] = 0.0;
   out_4638829646570817692[213] = 0.0;
   out_4638829646570817692[214] = 0.0;
   out_4638829646570817692[215] = 0.0;
   out_4638829646570817692[216] = 0.0;
   out_4638829646570817692[217] = 0.0;
   out_4638829646570817692[218] = 0.0;
   out_4638829646570817692[219] = 0.0;
   out_4638829646570817692[220] = 0.0;
   out_4638829646570817692[221] = 0.0;
   out_4638829646570817692[222] = 0.0;
   out_4638829646570817692[223] = 0.0;
   out_4638829646570817692[224] = 0.0;
   out_4638829646570817692[225] = 0.0;
   out_4638829646570817692[226] = 0.0;
   out_4638829646570817692[227] = 0.0;
   out_4638829646570817692[228] = 1.0;
   out_4638829646570817692[229] = 0.0;
   out_4638829646570817692[230] = 0.0;
   out_4638829646570817692[231] = 0.0;
   out_4638829646570817692[232] = 0.0;
   out_4638829646570817692[233] = 0.0;
   out_4638829646570817692[234] = 0.0;
   out_4638829646570817692[235] = 0.0;
   out_4638829646570817692[236] = 0.0;
   out_4638829646570817692[237] = 0.0;
   out_4638829646570817692[238] = 0.0;
   out_4638829646570817692[239] = 0.0;
   out_4638829646570817692[240] = 0.0;
   out_4638829646570817692[241] = 0.0;
   out_4638829646570817692[242] = 0.0;
   out_4638829646570817692[243] = 0.0;
   out_4638829646570817692[244] = 0.0;
   out_4638829646570817692[245] = 0.0;
   out_4638829646570817692[246] = 0.0;
   out_4638829646570817692[247] = 1.0;
   out_4638829646570817692[248] = 0.0;
   out_4638829646570817692[249] = 0.0;
   out_4638829646570817692[250] = 0.0;
   out_4638829646570817692[251] = 0.0;
   out_4638829646570817692[252] = 0.0;
   out_4638829646570817692[253] = 0.0;
   out_4638829646570817692[254] = 0.0;
   out_4638829646570817692[255] = 0.0;
   out_4638829646570817692[256] = 0.0;
   out_4638829646570817692[257] = 0.0;
   out_4638829646570817692[258] = 0.0;
   out_4638829646570817692[259] = 0.0;
   out_4638829646570817692[260] = 0.0;
   out_4638829646570817692[261] = 0.0;
   out_4638829646570817692[262] = 0.0;
   out_4638829646570817692[263] = 0.0;
   out_4638829646570817692[264] = 0.0;
   out_4638829646570817692[265] = 0.0;
   out_4638829646570817692[266] = 1.0;
   out_4638829646570817692[267] = 0.0;
   out_4638829646570817692[268] = 0.0;
   out_4638829646570817692[269] = 0.0;
   out_4638829646570817692[270] = 0.0;
   out_4638829646570817692[271] = 0.0;
   out_4638829646570817692[272] = 0.0;
   out_4638829646570817692[273] = 0.0;
   out_4638829646570817692[274] = 0.0;
   out_4638829646570817692[275] = 0.0;
   out_4638829646570817692[276] = 0.0;
   out_4638829646570817692[277] = 0.0;
   out_4638829646570817692[278] = 0.0;
   out_4638829646570817692[279] = 0.0;
   out_4638829646570817692[280] = 0.0;
   out_4638829646570817692[281] = 0.0;
   out_4638829646570817692[282] = 0.0;
   out_4638829646570817692[283] = 0.0;
   out_4638829646570817692[284] = 0.0;
   out_4638829646570817692[285] = 1.0;
   out_4638829646570817692[286] = 0.0;
   out_4638829646570817692[287] = 0.0;
   out_4638829646570817692[288] = 0.0;
   out_4638829646570817692[289] = 0.0;
   out_4638829646570817692[290] = 0.0;
   out_4638829646570817692[291] = 0.0;
   out_4638829646570817692[292] = 0.0;
   out_4638829646570817692[293] = 0.0;
   out_4638829646570817692[294] = 0.0;
   out_4638829646570817692[295] = 0.0;
   out_4638829646570817692[296] = 0.0;
   out_4638829646570817692[297] = 0.0;
   out_4638829646570817692[298] = 0.0;
   out_4638829646570817692[299] = 0.0;
   out_4638829646570817692[300] = 0.0;
   out_4638829646570817692[301] = 0.0;
   out_4638829646570817692[302] = 0.0;
   out_4638829646570817692[303] = 0.0;
   out_4638829646570817692[304] = 1.0;
   out_4638829646570817692[305] = 0.0;
   out_4638829646570817692[306] = 0.0;
   out_4638829646570817692[307] = 0.0;
   out_4638829646570817692[308] = 0.0;
   out_4638829646570817692[309] = 0.0;
   out_4638829646570817692[310] = 0.0;
   out_4638829646570817692[311] = 0.0;
   out_4638829646570817692[312] = 0.0;
   out_4638829646570817692[313] = 0.0;
   out_4638829646570817692[314] = 0.0;
   out_4638829646570817692[315] = 0.0;
   out_4638829646570817692[316] = 0.0;
   out_4638829646570817692[317] = 0.0;
   out_4638829646570817692[318] = 0.0;
   out_4638829646570817692[319] = 0.0;
   out_4638829646570817692[320] = 0.0;
   out_4638829646570817692[321] = 0.0;
   out_4638829646570817692[322] = 0.0;
   out_4638829646570817692[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8423527528664654392) {
   out_8423527528664654392[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8423527528664654392[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8423527528664654392[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8423527528664654392[3] = dt*state[12] + state[3];
   out_8423527528664654392[4] = dt*state[13] + state[4];
   out_8423527528664654392[5] = dt*state[14] + state[5];
   out_8423527528664654392[6] = state[6];
   out_8423527528664654392[7] = state[7];
   out_8423527528664654392[8] = state[8];
   out_8423527528664654392[9] = state[9];
   out_8423527528664654392[10] = state[10];
   out_8423527528664654392[11] = state[11];
   out_8423527528664654392[12] = state[12];
   out_8423527528664654392[13] = state[13];
   out_8423527528664654392[14] = state[14];
   out_8423527528664654392[15] = state[15];
   out_8423527528664654392[16] = state[16];
   out_8423527528664654392[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5019431801974944651) {
   out_5019431801974944651[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5019431801974944651[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5019431801974944651[2] = 0;
   out_5019431801974944651[3] = 0;
   out_5019431801974944651[4] = 0;
   out_5019431801974944651[5] = 0;
   out_5019431801974944651[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5019431801974944651[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5019431801974944651[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5019431801974944651[9] = 0;
   out_5019431801974944651[10] = 0;
   out_5019431801974944651[11] = 0;
   out_5019431801974944651[12] = 0;
   out_5019431801974944651[13] = 0;
   out_5019431801974944651[14] = 0;
   out_5019431801974944651[15] = 0;
   out_5019431801974944651[16] = 0;
   out_5019431801974944651[17] = 0;
   out_5019431801974944651[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5019431801974944651[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5019431801974944651[20] = 0;
   out_5019431801974944651[21] = 0;
   out_5019431801974944651[22] = 0;
   out_5019431801974944651[23] = 0;
   out_5019431801974944651[24] = 0;
   out_5019431801974944651[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5019431801974944651[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5019431801974944651[27] = 0;
   out_5019431801974944651[28] = 0;
   out_5019431801974944651[29] = 0;
   out_5019431801974944651[30] = 0;
   out_5019431801974944651[31] = 0;
   out_5019431801974944651[32] = 0;
   out_5019431801974944651[33] = 0;
   out_5019431801974944651[34] = 0;
   out_5019431801974944651[35] = 0;
   out_5019431801974944651[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5019431801974944651[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5019431801974944651[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5019431801974944651[39] = 0;
   out_5019431801974944651[40] = 0;
   out_5019431801974944651[41] = 0;
   out_5019431801974944651[42] = 0;
   out_5019431801974944651[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5019431801974944651[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5019431801974944651[45] = 0;
   out_5019431801974944651[46] = 0;
   out_5019431801974944651[47] = 0;
   out_5019431801974944651[48] = 0;
   out_5019431801974944651[49] = 0;
   out_5019431801974944651[50] = 0;
   out_5019431801974944651[51] = 0;
   out_5019431801974944651[52] = 0;
   out_5019431801974944651[53] = 0;
   out_5019431801974944651[54] = 0;
   out_5019431801974944651[55] = 0;
   out_5019431801974944651[56] = 0;
   out_5019431801974944651[57] = 1;
   out_5019431801974944651[58] = 0;
   out_5019431801974944651[59] = 0;
   out_5019431801974944651[60] = 0;
   out_5019431801974944651[61] = 0;
   out_5019431801974944651[62] = 0;
   out_5019431801974944651[63] = 0;
   out_5019431801974944651[64] = 0;
   out_5019431801974944651[65] = 0;
   out_5019431801974944651[66] = dt;
   out_5019431801974944651[67] = 0;
   out_5019431801974944651[68] = 0;
   out_5019431801974944651[69] = 0;
   out_5019431801974944651[70] = 0;
   out_5019431801974944651[71] = 0;
   out_5019431801974944651[72] = 0;
   out_5019431801974944651[73] = 0;
   out_5019431801974944651[74] = 0;
   out_5019431801974944651[75] = 0;
   out_5019431801974944651[76] = 1;
   out_5019431801974944651[77] = 0;
   out_5019431801974944651[78] = 0;
   out_5019431801974944651[79] = 0;
   out_5019431801974944651[80] = 0;
   out_5019431801974944651[81] = 0;
   out_5019431801974944651[82] = 0;
   out_5019431801974944651[83] = 0;
   out_5019431801974944651[84] = 0;
   out_5019431801974944651[85] = dt;
   out_5019431801974944651[86] = 0;
   out_5019431801974944651[87] = 0;
   out_5019431801974944651[88] = 0;
   out_5019431801974944651[89] = 0;
   out_5019431801974944651[90] = 0;
   out_5019431801974944651[91] = 0;
   out_5019431801974944651[92] = 0;
   out_5019431801974944651[93] = 0;
   out_5019431801974944651[94] = 0;
   out_5019431801974944651[95] = 1;
   out_5019431801974944651[96] = 0;
   out_5019431801974944651[97] = 0;
   out_5019431801974944651[98] = 0;
   out_5019431801974944651[99] = 0;
   out_5019431801974944651[100] = 0;
   out_5019431801974944651[101] = 0;
   out_5019431801974944651[102] = 0;
   out_5019431801974944651[103] = 0;
   out_5019431801974944651[104] = dt;
   out_5019431801974944651[105] = 0;
   out_5019431801974944651[106] = 0;
   out_5019431801974944651[107] = 0;
   out_5019431801974944651[108] = 0;
   out_5019431801974944651[109] = 0;
   out_5019431801974944651[110] = 0;
   out_5019431801974944651[111] = 0;
   out_5019431801974944651[112] = 0;
   out_5019431801974944651[113] = 0;
   out_5019431801974944651[114] = 1;
   out_5019431801974944651[115] = 0;
   out_5019431801974944651[116] = 0;
   out_5019431801974944651[117] = 0;
   out_5019431801974944651[118] = 0;
   out_5019431801974944651[119] = 0;
   out_5019431801974944651[120] = 0;
   out_5019431801974944651[121] = 0;
   out_5019431801974944651[122] = 0;
   out_5019431801974944651[123] = 0;
   out_5019431801974944651[124] = 0;
   out_5019431801974944651[125] = 0;
   out_5019431801974944651[126] = 0;
   out_5019431801974944651[127] = 0;
   out_5019431801974944651[128] = 0;
   out_5019431801974944651[129] = 0;
   out_5019431801974944651[130] = 0;
   out_5019431801974944651[131] = 0;
   out_5019431801974944651[132] = 0;
   out_5019431801974944651[133] = 1;
   out_5019431801974944651[134] = 0;
   out_5019431801974944651[135] = 0;
   out_5019431801974944651[136] = 0;
   out_5019431801974944651[137] = 0;
   out_5019431801974944651[138] = 0;
   out_5019431801974944651[139] = 0;
   out_5019431801974944651[140] = 0;
   out_5019431801974944651[141] = 0;
   out_5019431801974944651[142] = 0;
   out_5019431801974944651[143] = 0;
   out_5019431801974944651[144] = 0;
   out_5019431801974944651[145] = 0;
   out_5019431801974944651[146] = 0;
   out_5019431801974944651[147] = 0;
   out_5019431801974944651[148] = 0;
   out_5019431801974944651[149] = 0;
   out_5019431801974944651[150] = 0;
   out_5019431801974944651[151] = 0;
   out_5019431801974944651[152] = 1;
   out_5019431801974944651[153] = 0;
   out_5019431801974944651[154] = 0;
   out_5019431801974944651[155] = 0;
   out_5019431801974944651[156] = 0;
   out_5019431801974944651[157] = 0;
   out_5019431801974944651[158] = 0;
   out_5019431801974944651[159] = 0;
   out_5019431801974944651[160] = 0;
   out_5019431801974944651[161] = 0;
   out_5019431801974944651[162] = 0;
   out_5019431801974944651[163] = 0;
   out_5019431801974944651[164] = 0;
   out_5019431801974944651[165] = 0;
   out_5019431801974944651[166] = 0;
   out_5019431801974944651[167] = 0;
   out_5019431801974944651[168] = 0;
   out_5019431801974944651[169] = 0;
   out_5019431801974944651[170] = 0;
   out_5019431801974944651[171] = 1;
   out_5019431801974944651[172] = 0;
   out_5019431801974944651[173] = 0;
   out_5019431801974944651[174] = 0;
   out_5019431801974944651[175] = 0;
   out_5019431801974944651[176] = 0;
   out_5019431801974944651[177] = 0;
   out_5019431801974944651[178] = 0;
   out_5019431801974944651[179] = 0;
   out_5019431801974944651[180] = 0;
   out_5019431801974944651[181] = 0;
   out_5019431801974944651[182] = 0;
   out_5019431801974944651[183] = 0;
   out_5019431801974944651[184] = 0;
   out_5019431801974944651[185] = 0;
   out_5019431801974944651[186] = 0;
   out_5019431801974944651[187] = 0;
   out_5019431801974944651[188] = 0;
   out_5019431801974944651[189] = 0;
   out_5019431801974944651[190] = 1;
   out_5019431801974944651[191] = 0;
   out_5019431801974944651[192] = 0;
   out_5019431801974944651[193] = 0;
   out_5019431801974944651[194] = 0;
   out_5019431801974944651[195] = 0;
   out_5019431801974944651[196] = 0;
   out_5019431801974944651[197] = 0;
   out_5019431801974944651[198] = 0;
   out_5019431801974944651[199] = 0;
   out_5019431801974944651[200] = 0;
   out_5019431801974944651[201] = 0;
   out_5019431801974944651[202] = 0;
   out_5019431801974944651[203] = 0;
   out_5019431801974944651[204] = 0;
   out_5019431801974944651[205] = 0;
   out_5019431801974944651[206] = 0;
   out_5019431801974944651[207] = 0;
   out_5019431801974944651[208] = 0;
   out_5019431801974944651[209] = 1;
   out_5019431801974944651[210] = 0;
   out_5019431801974944651[211] = 0;
   out_5019431801974944651[212] = 0;
   out_5019431801974944651[213] = 0;
   out_5019431801974944651[214] = 0;
   out_5019431801974944651[215] = 0;
   out_5019431801974944651[216] = 0;
   out_5019431801974944651[217] = 0;
   out_5019431801974944651[218] = 0;
   out_5019431801974944651[219] = 0;
   out_5019431801974944651[220] = 0;
   out_5019431801974944651[221] = 0;
   out_5019431801974944651[222] = 0;
   out_5019431801974944651[223] = 0;
   out_5019431801974944651[224] = 0;
   out_5019431801974944651[225] = 0;
   out_5019431801974944651[226] = 0;
   out_5019431801974944651[227] = 0;
   out_5019431801974944651[228] = 1;
   out_5019431801974944651[229] = 0;
   out_5019431801974944651[230] = 0;
   out_5019431801974944651[231] = 0;
   out_5019431801974944651[232] = 0;
   out_5019431801974944651[233] = 0;
   out_5019431801974944651[234] = 0;
   out_5019431801974944651[235] = 0;
   out_5019431801974944651[236] = 0;
   out_5019431801974944651[237] = 0;
   out_5019431801974944651[238] = 0;
   out_5019431801974944651[239] = 0;
   out_5019431801974944651[240] = 0;
   out_5019431801974944651[241] = 0;
   out_5019431801974944651[242] = 0;
   out_5019431801974944651[243] = 0;
   out_5019431801974944651[244] = 0;
   out_5019431801974944651[245] = 0;
   out_5019431801974944651[246] = 0;
   out_5019431801974944651[247] = 1;
   out_5019431801974944651[248] = 0;
   out_5019431801974944651[249] = 0;
   out_5019431801974944651[250] = 0;
   out_5019431801974944651[251] = 0;
   out_5019431801974944651[252] = 0;
   out_5019431801974944651[253] = 0;
   out_5019431801974944651[254] = 0;
   out_5019431801974944651[255] = 0;
   out_5019431801974944651[256] = 0;
   out_5019431801974944651[257] = 0;
   out_5019431801974944651[258] = 0;
   out_5019431801974944651[259] = 0;
   out_5019431801974944651[260] = 0;
   out_5019431801974944651[261] = 0;
   out_5019431801974944651[262] = 0;
   out_5019431801974944651[263] = 0;
   out_5019431801974944651[264] = 0;
   out_5019431801974944651[265] = 0;
   out_5019431801974944651[266] = 1;
   out_5019431801974944651[267] = 0;
   out_5019431801974944651[268] = 0;
   out_5019431801974944651[269] = 0;
   out_5019431801974944651[270] = 0;
   out_5019431801974944651[271] = 0;
   out_5019431801974944651[272] = 0;
   out_5019431801974944651[273] = 0;
   out_5019431801974944651[274] = 0;
   out_5019431801974944651[275] = 0;
   out_5019431801974944651[276] = 0;
   out_5019431801974944651[277] = 0;
   out_5019431801974944651[278] = 0;
   out_5019431801974944651[279] = 0;
   out_5019431801974944651[280] = 0;
   out_5019431801974944651[281] = 0;
   out_5019431801974944651[282] = 0;
   out_5019431801974944651[283] = 0;
   out_5019431801974944651[284] = 0;
   out_5019431801974944651[285] = 1;
   out_5019431801974944651[286] = 0;
   out_5019431801974944651[287] = 0;
   out_5019431801974944651[288] = 0;
   out_5019431801974944651[289] = 0;
   out_5019431801974944651[290] = 0;
   out_5019431801974944651[291] = 0;
   out_5019431801974944651[292] = 0;
   out_5019431801974944651[293] = 0;
   out_5019431801974944651[294] = 0;
   out_5019431801974944651[295] = 0;
   out_5019431801974944651[296] = 0;
   out_5019431801974944651[297] = 0;
   out_5019431801974944651[298] = 0;
   out_5019431801974944651[299] = 0;
   out_5019431801974944651[300] = 0;
   out_5019431801974944651[301] = 0;
   out_5019431801974944651[302] = 0;
   out_5019431801974944651[303] = 0;
   out_5019431801974944651[304] = 1;
   out_5019431801974944651[305] = 0;
   out_5019431801974944651[306] = 0;
   out_5019431801974944651[307] = 0;
   out_5019431801974944651[308] = 0;
   out_5019431801974944651[309] = 0;
   out_5019431801974944651[310] = 0;
   out_5019431801974944651[311] = 0;
   out_5019431801974944651[312] = 0;
   out_5019431801974944651[313] = 0;
   out_5019431801974944651[314] = 0;
   out_5019431801974944651[315] = 0;
   out_5019431801974944651[316] = 0;
   out_5019431801974944651[317] = 0;
   out_5019431801974944651[318] = 0;
   out_5019431801974944651[319] = 0;
   out_5019431801974944651[320] = 0;
   out_5019431801974944651[321] = 0;
   out_5019431801974944651[322] = 0;
   out_5019431801974944651[323] = 1;
}
void h_4(double *state, double *unused, double *out_7192343241669034615) {
   out_7192343241669034615[0] = state[6] + state[9];
   out_7192343241669034615[1] = state[7] + state[10];
   out_7192343241669034615[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_867022436726910120) {
   out_867022436726910120[0] = 0;
   out_867022436726910120[1] = 0;
   out_867022436726910120[2] = 0;
   out_867022436726910120[3] = 0;
   out_867022436726910120[4] = 0;
   out_867022436726910120[5] = 0;
   out_867022436726910120[6] = 1;
   out_867022436726910120[7] = 0;
   out_867022436726910120[8] = 0;
   out_867022436726910120[9] = 1;
   out_867022436726910120[10] = 0;
   out_867022436726910120[11] = 0;
   out_867022436726910120[12] = 0;
   out_867022436726910120[13] = 0;
   out_867022436726910120[14] = 0;
   out_867022436726910120[15] = 0;
   out_867022436726910120[16] = 0;
   out_867022436726910120[17] = 0;
   out_867022436726910120[18] = 0;
   out_867022436726910120[19] = 0;
   out_867022436726910120[20] = 0;
   out_867022436726910120[21] = 0;
   out_867022436726910120[22] = 0;
   out_867022436726910120[23] = 0;
   out_867022436726910120[24] = 0;
   out_867022436726910120[25] = 1;
   out_867022436726910120[26] = 0;
   out_867022436726910120[27] = 0;
   out_867022436726910120[28] = 1;
   out_867022436726910120[29] = 0;
   out_867022436726910120[30] = 0;
   out_867022436726910120[31] = 0;
   out_867022436726910120[32] = 0;
   out_867022436726910120[33] = 0;
   out_867022436726910120[34] = 0;
   out_867022436726910120[35] = 0;
   out_867022436726910120[36] = 0;
   out_867022436726910120[37] = 0;
   out_867022436726910120[38] = 0;
   out_867022436726910120[39] = 0;
   out_867022436726910120[40] = 0;
   out_867022436726910120[41] = 0;
   out_867022436726910120[42] = 0;
   out_867022436726910120[43] = 0;
   out_867022436726910120[44] = 1;
   out_867022436726910120[45] = 0;
   out_867022436726910120[46] = 0;
   out_867022436726910120[47] = 1;
   out_867022436726910120[48] = 0;
   out_867022436726910120[49] = 0;
   out_867022436726910120[50] = 0;
   out_867022436726910120[51] = 0;
   out_867022436726910120[52] = 0;
   out_867022436726910120[53] = 0;
}
void h_10(double *state, double *unused, double *out_3224371044584597979) {
   out_3224371044584597979[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3224371044584597979[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3224371044584597979[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7508552770560243540) {
   out_7508552770560243540[0] = 0;
   out_7508552770560243540[1] = 9.8100000000000005*cos(state[1]);
   out_7508552770560243540[2] = 0;
   out_7508552770560243540[3] = 0;
   out_7508552770560243540[4] = -state[8];
   out_7508552770560243540[5] = state[7];
   out_7508552770560243540[6] = 0;
   out_7508552770560243540[7] = state[5];
   out_7508552770560243540[8] = -state[4];
   out_7508552770560243540[9] = 0;
   out_7508552770560243540[10] = 0;
   out_7508552770560243540[11] = 0;
   out_7508552770560243540[12] = 1;
   out_7508552770560243540[13] = 0;
   out_7508552770560243540[14] = 0;
   out_7508552770560243540[15] = 1;
   out_7508552770560243540[16] = 0;
   out_7508552770560243540[17] = 0;
   out_7508552770560243540[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7508552770560243540[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7508552770560243540[20] = 0;
   out_7508552770560243540[21] = state[8];
   out_7508552770560243540[22] = 0;
   out_7508552770560243540[23] = -state[6];
   out_7508552770560243540[24] = -state[5];
   out_7508552770560243540[25] = 0;
   out_7508552770560243540[26] = state[3];
   out_7508552770560243540[27] = 0;
   out_7508552770560243540[28] = 0;
   out_7508552770560243540[29] = 0;
   out_7508552770560243540[30] = 0;
   out_7508552770560243540[31] = 1;
   out_7508552770560243540[32] = 0;
   out_7508552770560243540[33] = 0;
   out_7508552770560243540[34] = 1;
   out_7508552770560243540[35] = 0;
   out_7508552770560243540[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7508552770560243540[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7508552770560243540[38] = 0;
   out_7508552770560243540[39] = -state[7];
   out_7508552770560243540[40] = state[6];
   out_7508552770560243540[41] = 0;
   out_7508552770560243540[42] = state[4];
   out_7508552770560243540[43] = -state[3];
   out_7508552770560243540[44] = 0;
   out_7508552770560243540[45] = 0;
   out_7508552770560243540[46] = 0;
   out_7508552770560243540[47] = 0;
   out_7508552770560243540[48] = 0;
   out_7508552770560243540[49] = 0;
   out_7508552770560243540[50] = 1;
   out_7508552770560243540[51] = 0;
   out_7508552770560243540[52] = 0;
   out_7508552770560243540[53] = 1;
}
void h_13(double *state, double *unused, double *out_2287044983133942451) {
   out_2287044983133942451[0] = state[3];
   out_2287044983133942451[1] = state[4];
   out_2287044983133942451[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4700777900029434144) {
   out_4700777900029434144[0] = 0;
   out_4700777900029434144[1] = 0;
   out_4700777900029434144[2] = 0;
   out_4700777900029434144[3] = 1;
   out_4700777900029434144[4] = 0;
   out_4700777900029434144[5] = 0;
   out_4700777900029434144[6] = 0;
   out_4700777900029434144[7] = 0;
   out_4700777900029434144[8] = 0;
   out_4700777900029434144[9] = 0;
   out_4700777900029434144[10] = 0;
   out_4700777900029434144[11] = 0;
   out_4700777900029434144[12] = 0;
   out_4700777900029434144[13] = 0;
   out_4700777900029434144[14] = 0;
   out_4700777900029434144[15] = 0;
   out_4700777900029434144[16] = 0;
   out_4700777900029434144[17] = 0;
   out_4700777900029434144[18] = 0;
   out_4700777900029434144[19] = 0;
   out_4700777900029434144[20] = 0;
   out_4700777900029434144[21] = 0;
   out_4700777900029434144[22] = 1;
   out_4700777900029434144[23] = 0;
   out_4700777900029434144[24] = 0;
   out_4700777900029434144[25] = 0;
   out_4700777900029434144[26] = 0;
   out_4700777900029434144[27] = 0;
   out_4700777900029434144[28] = 0;
   out_4700777900029434144[29] = 0;
   out_4700777900029434144[30] = 0;
   out_4700777900029434144[31] = 0;
   out_4700777900029434144[32] = 0;
   out_4700777900029434144[33] = 0;
   out_4700777900029434144[34] = 0;
   out_4700777900029434144[35] = 0;
   out_4700777900029434144[36] = 0;
   out_4700777900029434144[37] = 0;
   out_4700777900029434144[38] = 0;
   out_4700777900029434144[39] = 0;
   out_4700777900029434144[40] = 0;
   out_4700777900029434144[41] = 1;
   out_4700777900029434144[42] = 0;
   out_4700777900029434144[43] = 0;
   out_4700777900029434144[44] = 0;
   out_4700777900029434144[45] = 0;
   out_4700777900029434144[46] = 0;
   out_4700777900029434144[47] = 0;
   out_4700777900029434144[48] = 0;
   out_4700777900029434144[49] = 0;
   out_4700777900029434144[50] = 0;
   out_4700777900029434144[51] = 0;
   out_4700777900029434144[52] = 0;
   out_4700777900029434144[53] = 0;
}
void h_14(double *state, double *unused, double *out_3617394312511354333) {
   out_3617394312511354333[0] = state[6];
   out_3617394312511354333[1] = state[7];
   out_3617394312511354333[2] = state[8];
}
void H_14(double *state, double *unused, double *out_3949810869022282416) {
   out_3949810869022282416[0] = 0;
   out_3949810869022282416[1] = 0;
   out_3949810869022282416[2] = 0;
   out_3949810869022282416[3] = 0;
   out_3949810869022282416[4] = 0;
   out_3949810869022282416[5] = 0;
   out_3949810869022282416[6] = 1;
   out_3949810869022282416[7] = 0;
   out_3949810869022282416[8] = 0;
   out_3949810869022282416[9] = 0;
   out_3949810869022282416[10] = 0;
   out_3949810869022282416[11] = 0;
   out_3949810869022282416[12] = 0;
   out_3949810869022282416[13] = 0;
   out_3949810869022282416[14] = 0;
   out_3949810869022282416[15] = 0;
   out_3949810869022282416[16] = 0;
   out_3949810869022282416[17] = 0;
   out_3949810869022282416[18] = 0;
   out_3949810869022282416[19] = 0;
   out_3949810869022282416[20] = 0;
   out_3949810869022282416[21] = 0;
   out_3949810869022282416[22] = 0;
   out_3949810869022282416[23] = 0;
   out_3949810869022282416[24] = 0;
   out_3949810869022282416[25] = 1;
   out_3949810869022282416[26] = 0;
   out_3949810869022282416[27] = 0;
   out_3949810869022282416[28] = 0;
   out_3949810869022282416[29] = 0;
   out_3949810869022282416[30] = 0;
   out_3949810869022282416[31] = 0;
   out_3949810869022282416[32] = 0;
   out_3949810869022282416[33] = 0;
   out_3949810869022282416[34] = 0;
   out_3949810869022282416[35] = 0;
   out_3949810869022282416[36] = 0;
   out_3949810869022282416[37] = 0;
   out_3949810869022282416[38] = 0;
   out_3949810869022282416[39] = 0;
   out_3949810869022282416[40] = 0;
   out_3949810869022282416[41] = 0;
   out_3949810869022282416[42] = 0;
   out_3949810869022282416[43] = 0;
   out_3949810869022282416[44] = 1;
   out_3949810869022282416[45] = 0;
   out_3949810869022282416[46] = 0;
   out_3949810869022282416[47] = 0;
   out_3949810869022282416[48] = 0;
   out_3949810869022282416[49] = 0;
   out_3949810869022282416[50] = 0;
   out_3949810869022282416[51] = 0;
   out_3949810869022282416[52] = 0;
   out_3949810869022282416[53] = 0;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_6914093874610791025) {
  err_fun(nom_x, delta_x, out_6914093874610791025);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1865911222208342411) {
  inv_err_fun(nom_x, true_x, out_1865911222208342411);
}
void pose_H_mod_fun(double *state, double *out_4638829646570817692) {
  H_mod_fun(state, out_4638829646570817692);
}
void pose_f_fun(double *state, double dt, double *out_8423527528664654392) {
  f_fun(state,  dt, out_8423527528664654392);
}
void pose_F_fun(double *state, double dt, double *out_5019431801974944651) {
  F_fun(state,  dt, out_5019431801974944651);
}
void pose_h_4(double *state, double *unused, double *out_7192343241669034615) {
  h_4(state, unused, out_7192343241669034615);
}
void pose_H_4(double *state, double *unused, double *out_867022436726910120) {
  H_4(state, unused, out_867022436726910120);
}
void pose_h_10(double *state, double *unused, double *out_3224371044584597979) {
  h_10(state, unused, out_3224371044584597979);
}
void pose_H_10(double *state, double *unused, double *out_7508552770560243540) {
  H_10(state, unused, out_7508552770560243540);
}
void pose_h_13(double *state, double *unused, double *out_2287044983133942451) {
  h_13(state, unused, out_2287044983133942451);
}
void pose_H_13(double *state, double *unused, double *out_4700777900029434144) {
  H_13(state, unused, out_4700777900029434144);
}
void pose_h_14(double *state, double *unused, double *out_3617394312511354333) {
  h_14(state, unused, out_3617394312511354333);
}
void pose_H_14(double *state, double *unused, double *out_3949810869022282416) {
  H_14(state, unused, out_3949810869022282416);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
