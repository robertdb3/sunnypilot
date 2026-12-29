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
void err_fun(double *nom_x, double *delta_x, double *out_6426509192756067379) {
   out_6426509192756067379[0] = delta_x[0] + nom_x[0];
   out_6426509192756067379[1] = delta_x[1] + nom_x[1];
   out_6426509192756067379[2] = delta_x[2] + nom_x[2];
   out_6426509192756067379[3] = delta_x[3] + nom_x[3];
   out_6426509192756067379[4] = delta_x[4] + nom_x[4];
   out_6426509192756067379[5] = delta_x[5] + nom_x[5];
   out_6426509192756067379[6] = delta_x[6] + nom_x[6];
   out_6426509192756067379[7] = delta_x[7] + nom_x[7];
   out_6426509192756067379[8] = delta_x[8] + nom_x[8];
   out_6426509192756067379[9] = delta_x[9] + nom_x[9];
   out_6426509192756067379[10] = delta_x[10] + nom_x[10];
   out_6426509192756067379[11] = delta_x[11] + nom_x[11];
   out_6426509192756067379[12] = delta_x[12] + nom_x[12];
   out_6426509192756067379[13] = delta_x[13] + nom_x[13];
   out_6426509192756067379[14] = delta_x[14] + nom_x[14];
   out_6426509192756067379[15] = delta_x[15] + nom_x[15];
   out_6426509192756067379[16] = delta_x[16] + nom_x[16];
   out_6426509192756067379[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5214252381291572998) {
   out_5214252381291572998[0] = -nom_x[0] + true_x[0];
   out_5214252381291572998[1] = -nom_x[1] + true_x[1];
   out_5214252381291572998[2] = -nom_x[2] + true_x[2];
   out_5214252381291572998[3] = -nom_x[3] + true_x[3];
   out_5214252381291572998[4] = -nom_x[4] + true_x[4];
   out_5214252381291572998[5] = -nom_x[5] + true_x[5];
   out_5214252381291572998[6] = -nom_x[6] + true_x[6];
   out_5214252381291572998[7] = -nom_x[7] + true_x[7];
   out_5214252381291572998[8] = -nom_x[8] + true_x[8];
   out_5214252381291572998[9] = -nom_x[9] + true_x[9];
   out_5214252381291572998[10] = -nom_x[10] + true_x[10];
   out_5214252381291572998[11] = -nom_x[11] + true_x[11];
   out_5214252381291572998[12] = -nom_x[12] + true_x[12];
   out_5214252381291572998[13] = -nom_x[13] + true_x[13];
   out_5214252381291572998[14] = -nom_x[14] + true_x[14];
   out_5214252381291572998[15] = -nom_x[15] + true_x[15];
   out_5214252381291572998[16] = -nom_x[16] + true_x[16];
   out_5214252381291572998[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5974408231441261092) {
   out_5974408231441261092[0] = 1.0;
   out_5974408231441261092[1] = 0.0;
   out_5974408231441261092[2] = 0.0;
   out_5974408231441261092[3] = 0.0;
   out_5974408231441261092[4] = 0.0;
   out_5974408231441261092[5] = 0.0;
   out_5974408231441261092[6] = 0.0;
   out_5974408231441261092[7] = 0.0;
   out_5974408231441261092[8] = 0.0;
   out_5974408231441261092[9] = 0.0;
   out_5974408231441261092[10] = 0.0;
   out_5974408231441261092[11] = 0.0;
   out_5974408231441261092[12] = 0.0;
   out_5974408231441261092[13] = 0.0;
   out_5974408231441261092[14] = 0.0;
   out_5974408231441261092[15] = 0.0;
   out_5974408231441261092[16] = 0.0;
   out_5974408231441261092[17] = 0.0;
   out_5974408231441261092[18] = 0.0;
   out_5974408231441261092[19] = 1.0;
   out_5974408231441261092[20] = 0.0;
   out_5974408231441261092[21] = 0.0;
   out_5974408231441261092[22] = 0.0;
   out_5974408231441261092[23] = 0.0;
   out_5974408231441261092[24] = 0.0;
   out_5974408231441261092[25] = 0.0;
   out_5974408231441261092[26] = 0.0;
   out_5974408231441261092[27] = 0.0;
   out_5974408231441261092[28] = 0.0;
   out_5974408231441261092[29] = 0.0;
   out_5974408231441261092[30] = 0.0;
   out_5974408231441261092[31] = 0.0;
   out_5974408231441261092[32] = 0.0;
   out_5974408231441261092[33] = 0.0;
   out_5974408231441261092[34] = 0.0;
   out_5974408231441261092[35] = 0.0;
   out_5974408231441261092[36] = 0.0;
   out_5974408231441261092[37] = 0.0;
   out_5974408231441261092[38] = 1.0;
   out_5974408231441261092[39] = 0.0;
   out_5974408231441261092[40] = 0.0;
   out_5974408231441261092[41] = 0.0;
   out_5974408231441261092[42] = 0.0;
   out_5974408231441261092[43] = 0.0;
   out_5974408231441261092[44] = 0.0;
   out_5974408231441261092[45] = 0.0;
   out_5974408231441261092[46] = 0.0;
   out_5974408231441261092[47] = 0.0;
   out_5974408231441261092[48] = 0.0;
   out_5974408231441261092[49] = 0.0;
   out_5974408231441261092[50] = 0.0;
   out_5974408231441261092[51] = 0.0;
   out_5974408231441261092[52] = 0.0;
   out_5974408231441261092[53] = 0.0;
   out_5974408231441261092[54] = 0.0;
   out_5974408231441261092[55] = 0.0;
   out_5974408231441261092[56] = 0.0;
   out_5974408231441261092[57] = 1.0;
   out_5974408231441261092[58] = 0.0;
   out_5974408231441261092[59] = 0.0;
   out_5974408231441261092[60] = 0.0;
   out_5974408231441261092[61] = 0.0;
   out_5974408231441261092[62] = 0.0;
   out_5974408231441261092[63] = 0.0;
   out_5974408231441261092[64] = 0.0;
   out_5974408231441261092[65] = 0.0;
   out_5974408231441261092[66] = 0.0;
   out_5974408231441261092[67] = 0.0;
   out_5974408231441261092[68] = 0.0;
   out_5974408231441261092[69] = 0.0;
   out_5974408231441261092[70] = 0.0;
   out_5974408231441261092[71] = 0.0;
   out_5974408231441261092[72] = 0.0;
   out_5974408231441261092[73] = 0.0;
   out_5974408231441261092[74] = 0.0;
   out_5974408231441261092[75] = 0.0;
   out_5974408231441261092[76] = 1.0;
   out_5974408231441261092[77] = 0.0;
   out_5974408231441261092[78] = 0.0;
   out_5974408231441261092[79] = 0.0;
   out_5974408231441261092[80] = 0.0;
   out_5974408231441261092[81] = 0.0;
   out_5974408231441261092[82] = 0.0;
   out_5974408231441261092[83] = 0.0;
   out_5974408231441261092[84] = 0.0;
   out_5974408231441261092[85] = 0.0;
   out_5974408231441261092[86] = 0.0;
   out_5974408231441261092[87] = 0.0;
   out_5974408231441261092[88] = 0.0;
   out_5974408231441261092[89] = 0.0;
   out_5974408231441261092[90] = 0.0;
   out_5974408231441261092[91] = 0.0;
   out_5974408231441261092[92] = 0.0;
   out_5974408231441261092[93] = 0.0;
   out_5974408231441261092[94] = 0.0;
   out_5974408231441261092[95] = 1.0;
   out_5974408231441261092[96] = 0.0;
   out_5974408231441261092[97] = 0.0;
   out_5974408231441261092[98] = 0.0;
   out_5974408231441261092[99] = 0.0;
   out_5974408231441261092[100] = 0.0;
   out_5974408231441261092[101] = 0.0;
   out_5974408231441261092[102] = 0.0;
   out_5974408231441261092[103] = 0.0;
   out_5974408231441261092[104] = 0.0;
   out_5974408231441261092[105] = 0.0;
   out_5974408231441261092[106] = 0.0;
   out_5974408231441261092[107] = 0.0;
   out_5974408231441261092[108] = 0.0;
   out_5974408231441261092[109] = 0.0;
   out_5974408231441261092[110] = 0.0;
   out_5974408231441261092[111] = 0.0;
   out_5974408231441261092[112] = 0.0;
   out_5974408231441261092[113] = 0.0;
   out_5974408231441261092[114] = 1.0;
   out_5974408231441261092[115] = 0.0;
   out_5974408231441261092[116] = 0.0;
   out_5974408231441261092[117] = 0.0;
   out_5974408231441261092[118] = 0.0;
   out_5974408231441261092[119] = 0.0;
   out_5974408231441261092[120] = 0.0;
   out_5974408231441261092[121] = 0.0;
   out_5974408231441261092[122] = 0.0;
   out_5974408231441261092[123] = 0.0;
   out_5974408231441261092[124] = 0.0;
   out_5974408231441261092[125] = 0.0;
   out_5974408231441261092[126] = 0.0;
   out_5974408231441261092[127] = 0.0;
   out_5974408231441261092[128] = 0.0;
   out_5974408231441261092[129] = 0.0;
   out_5974408231441261092[130] = 0.0;
   out_5974408231441261092[131] = 0.0;
   out_5974408231441261092[132] = 0.0;
   out_5974408231441261092[133] = 1.0;
   out_5974408231441261092[134] = 0.0;
   out_5974408231441261092[135] = 0.0;
   out_5974408231441261092[136] = 0.0;
   out_5974408231441261092[137] = 0.0;
   out_5974408231441261092[138] = 0.0;
   out_5974408231441261092[139] = 0.0;
   out_5974408231441261092[140] = 0.0;
   out_5974408231441261092[141] = 0.0;
   out_5974408231441261092[142] = 0.0;
   out_5974408231441261092[143] = 0.0;
   out_5974408231441261092[144] = 0.0;
   out_5974408231441261092[145] = 0.0;
   out_5974408231441261092[146] = 0.0;
   out_5974408231441261092[147] = 0.0;
   out_5974408231441261092[148] = 0.0;
   out_5974408231441261092[149] = 0.0;
   out_5974408231441261092[150] = 0.0;
   out_5974408231441261092[151] = 0.0;
   out_5974408231441261092[152] = 1.0;
   out_5974408231441261092[153] = 0.0;
   out_5974408231441261092[154] = 0.0;
   out_5974408231441261092[155] = 0.0;
   out_5974408231441261092[156] = 0.0;
   out_5974408231441261092[157] = 0.0;
   out_5974408231441261092[158] = 0.0;
   out_5974408231441261092[159] = 0.0;
   out_5974408231441261092[160] = 0.0;
   out_5974408231441261092[161] = 0.0;
   out_5974408231441261092[162] = 0.0;
   out_5974408231441261092[163] = 0.0;
   out_5974408231441261092[164] = 0.0;
   out_5974408231441261092[165] = 0.0;
   out_5974408231441261092[166] = 0.0;
   out_5974408231441261092[167] = 0.0;
   out_5974408231441261092[168] = 0.0;
   out_5974408231441261092[169] = 0.0;
   out_5974408231441261092[170] = 0.0;
   out_5974408231441261092[171] = 1.0;
   out_5974408231441261092[172] = 0.0;
   out_5974408231441261092[173] = 0.0;
   out_5974408231441261092[174] = 0.0;
   out_5974408231441261092[175] = 0.0;
   out_5974408231441261092[176] = 0.0;
   out_5974408231441261092[177] = 0.0;
   out_5974408231441261092[178] = 0.0;
   out_5974408231441261092[179] = 0.0;
   out_5974408231441261092[180] = 0.0;
   out_5974408231441261092[181] = 0.0;
   out_5974408231441261092[182] = 0.0;
   out_5974408231441261092[183] = 0.0;
   out_5974408231441261092[184] = 0.0;
   out_5974408231441261092[185] = 0.0;
   out_5974408231441261092[186] = 0.0;
   out_5974408231441261092[187] = 0.0;
   out_5974408231441261092[188] = 0.0;
   out_5974408231441261092[189] = 0.0;
   out_5974408231441261092[190] = 1.0;
   out_5974408231441261092[191] = 0.0;
   out_5974408231441261092[192] = 0.0;
   out_5974408231441261092[193] = 0.0;
   out_5974408231441261092[194] = 0.0;
   out_5974408231441261092[195] = 0.0;
   out_5974408231441261092[196] = 0.0;
   out_5974408231441261092[197] = 0.0;
   out_5974408231441261092[198] = 0.0;
   out_5974408231441261092[199] = 0.0;
   out_5974408231441261092[200] = 0.0;
   out_5974408231441261092[201] = 0.0;
   out_5974408231441261092[202] = 0.0;
   out_5974408231441261092[203] = 0.0;
   out_5974408231441261092[204] = 0.0;
   out_5974408231441261092[205] = 0.0;
   out_5974408231441261092[206] = 0.0;
   out_5974408231441261092[207] = 0.0;
   out_5974408231441261092[208] = 0.0;
   out_5974408231441261092[209] = 1.0;
   out_5974408231441261092[210] = 0.0;
   out_5974408231441261092[211] = 0.0;
   out_5974408231441261092[212] = 0.0;
   out_5974408231441261092[213] = 0.0;
   out_5974408231441261092[214] = 0.0;
   out_5974408231441261092[215] = 0.0;
   out_5974408231441261092[216] = 0.0;
   out_5974408231441261092[217] = 0.0;
   out_5974408231441261092[218] = 0.0;
   out_5974408231441261092[219] = 0.0;
   out_5974408231441261092[220] = 0.0;
   out_5974408231441261092[221] = 0.0;
   out_5974408231441261092[222] = 0.0;
   out_5974408231441261092[223] = 0.0;
   out_5974408231441261092[224] = 0.0;
   out_5974408231441261092[225] = 0.0;
   out_5974408231441261092[226] = 0.0;
   out_5974408231441261092[227] = 0.0;
   out_5974408231441261092[228] = 1.0;
   out_5974408231441261092[229] = 0.0;
   out_5974408231441261092[230] = 0.0;
   out_5974408231441261092[231] = 0.0;
   out_5974408231441261092[232] = 0.0;
   out_5974408231441261092[233] = 0.0;
   out_5974408231441261092[234] = 0.0;
   out_5974408231441261092[235] = 0.0;
   out_5974408231441261092[236] = 0.0;
   out_5974408231441261092[237] = 0.0;
   out_5974408231441261092[238] = 0.0;
   out_5974408231441261092[239] = 0.0;
   out_5974408231441261092[240] = 0.0;
   out_5974408231441261092[241] = 0.0;
   out_5974408231441261092[242] = 0.0;
   out_5974408231441261092[243] = 0.0;
   out_5974408231441261092[244] = 0.0;
   out_5974408231441261092[245] = 0.0;
   out_5974408231441261092[246] = 0.0;
   out_5974408231441261092[247] = 1.0;
   out_5974408231441261092[248] = 0.0;
   out_5974408231441261092[249] = 0.0;
   out_5974408231441261092[250] = 0.0;
   out_5974408231441261092[251] = 0.0;
   out_5974408231441261092[252] = 0.0;
   out_5974408231441261092[253] = 0.0;
   out_5974408231441261092[254] = 0.0;
   out_5974408231441261092[255] = 0.0;
   out_5974408231441261092[256] = 0.0;
   out_5974408231441261092[257] = 0.0;
   out_5974408231441261092[258] = 0.0;
   out_5974408231441261092[259] = 0.0;
   out_5974408231441261092[260] = 0.0;
   out_5974408231441261092[261] = 0.0;
   out_5974408231441261092[262] = 0.0;
   out_5974408231441261092[263] = 0.0;
   out_5974408231441261092[264] = 0.0;
   out_5974408231441261092[265] = 0.0;
   out_5974408231441261092[266] = 1.0;
   out_5974408231441261092[267] = 0.0;
   out_5974408231441261092[268] = 0.0;
   out_5974408231441261092[269] = 0.0;
   out_5974408231441261092[270] = 0.0;
   out_5974408231441261092[271] = 0.0;
   out_5974408231441261092[272] = 0.0;
   out_5974408231441261092[273] = 0.0;
   out_5974408231441261092[274] = 0.0;
   out_5974408231441261092[275] = 0.0;
   out_5974408231441261092[276] = 0.0;
   out_5974408231441261092[277] = 0.0;
   out_5974408231441261092[278] = 0.0;
   out_5974408231441261092[279] = 0.0;
   out_5974408231441261092[280] = 0.0;
   out_5974408231441261092[281] = 0.0;
   out_5974408231441261092[282] = 0.0;
   out_5974408231441261092[283] = 0.0;
   out_5974408231441261092[284] = 0.0;
   out_5974408231441261092[285] = 1.0;
   out_5974408231441261092[286] = 0.0;
   out_5974408231441261092[287] = 0.0;
   out_5974408231441261092[288] = 0.0;
   out_5974408231441261092[289] = 0.0;
   out_5974408231441261092[290] = 0.0;
   out_5974408231441261092[291] = 0.0;
   out_5974408231441261092[292] = 0.0;
   out_5974408231441261092[293] = 0.0;
   out_5974408231441261092[294] = 0.0;
   out_5974408231441261092[295] = 0.0;
   out_5974408231441261092[296] = 0.0;
   out_5974408231441261092[297] = 0.0;
   out_5974408231441261092[298] = 0.0;
   out_5974408231441261092[299] = 0.0;
   out_5974408231441261092[300] = 0.0;
   out_5974408231441261092[301] = 0.0;
   out_5974408231441261092[302] = 0.0;
   out_5974408231441261092[303] = 0.0;
   out_5974408231441261092[304] = 1.0;
   out_5974408231441261092[305] = 0.0;
   out_5974408231441261092[306] = 0.0;
   out_5974408231441261092[307] = 0.0;
   out_5974408231441261092[308] = 0.0;
   out_5974408231441261092[309] = 0.0;
   out_5974408231441261092[310] = 0.0;
   out_5974408231441261092[311] = 0.0;
   out_5974408231441261092[312] = 0.0;
   out_5974408231441261092[313] = 0.0;
   out_5974408231441261092[314] = 0.0;
   out_5974408231441261092[315] = 0.0;
   out_5974408231441261092[316] = 0.0;
   out_5974408231441261092[317] = 0.0;
   out_5974408231441261092[318] = 0.0;
   out_5974408231441261092[319] = 0.0;
   out_5974408231441261092[320] = 0.0;
   out_5974408231441261092[321] = 0.0;
   out_5974408231441261092[322] = 0.0;
   out_5974408231441261092[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1262789008729268832) {
   out_1262789008729268832[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1262789008729268832[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1262789008729268832[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1262789008729268832[3] = dt*state[12] + state[3];
   out_1262789008729268832[4] = dt*state[13] + state[4];
   out_1262789008729268832[5] = dt*state[14] + state[5];
   out_1262789008729268832[6] = state[6];
   out_1262789008729268832[7] = state[7];
   out_1262789008729268832[8] = state[8];
   out_1262789008729268832[9] = state[9];
   out_1262789008729268832[10] = state[10];
   out_1262789008729268832[11] = state[11];
   out_1262789008729268832[12] = state[12];
   out_1262789008729268832[13] = state[13];
   out_1262789008729268832[14] = state[14];
   out_1262789008729268832[15] = state[15];
   out_1262789008729268832[16] = state[16];
   out_1262789008729268832[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1744740353242030214) {
   out_1744740353242030214[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1744740353242030214[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1744740353242030214[2] = 0;
   out_1744740353242030214[3] = 0;
   out_1744740353242030214[4] = 0;
   out_1744740353242030214[5] = 0;
   out_1744740353242030214[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1744740353242030214[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1744740353242030214[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1744740353242030214[9] = 0;
   out_1744740353242030214[10] = 0;
   out_1744740353242030214[11] = 0;
   out_1744740353242030214[12] = 0;
   out_1744740353242030214[13] = 0;
   out_1744740353242030214[14] = 0;
   out_1744740353242030214[15] = 0;
   out_1744740353242030214[16] = 0;
   out_1744740353242030214[17] = 0;
   out_1744740353242030214[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1744740353242030214[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1744740353242030214[20] = 0;
   out_1744740353242030214[21] = 0;
   out_1744740353242030214[22] = 0;
   out_1744740353242030214[23] = 0;
   out_1744740353242030214[24] = 0;
   out_1744740353242030214[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1744740353242030214[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1744740353242030214[27] = 0;
   out_1744740353242030214[28] = 0;
   out_1744740353242030214[29] = 0;
   out_1744740353242030214[30] = 0;
   out_1744740353242030214[31] = 0;
   out_1744740353242030214[32] = 0;
   out_1744740353242030214[33] = 0;
   out_1744740353242030214[34] = 0;
   out_1744740353242030214[35] = 0;
   out_1744740353242030214[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1744740353242030214[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1744740353242030214[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1744740353242030214[39] = 0;
   out_1744740353242030214[40] = 0;
   out_1744740353242030214[41] = 0;
   out_1744740353242030214[42] = 0;
   out_1744740353242030214[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1744740353242030214[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1744740353242030214[45] = 0;
   out_1744740353242030214[46] = 0;
   out_1744740353242030214[47] = 0;
   out_1744740353242030214[48] = 0;
   out_1744740353242030214[49] = 0;
   out_1744740353242030214[50] = 0;
   out_1744740353242030214[51] = 0;
   out_1744740353242030214[52] = 0;
   out_1744740353242030214[53] = 0;
   out_1744740353242030214[54] = 0;
   out_1744740353242030214[55] = 0;
   out_1744740353242030214[56] = 0;
   out_1744740353242030214[57] = 1;
   out_1744740353242030214[58] = 0;
   out_1744740353242030214[59] = 0;
   out_1744740353242030214[60] = 0;
   out_1744740353242030214[61] = 0;
   out_1744740353242030214[62] = 0;
   out_1744740353242030214[63] = 0;
   out_1744740353242030214[64] = 0;
   out_1744740353242030214[65] = 0;
   out_1744740353242030214[66] = dt;
   out_1744740353242030214[67] = 0;
   out_1744740353242030214[68] = 0;
   out_1744740353242030214[69] = 0;
   out_1744740353242030214[70] = 0;
   out_1744740353242030214[71] = 0;
   out_1744740353242030214[72] = 0;
   out_1744740353242030214[73] = 0;
   out_1744740353242030214[74] = 0;
   out_1744740353242030214[75] = 0;
   out_1744740353242030214[76] = 1;
   out_1744740353242030214[77] = 0;
   out_1744740353242030214[78] = 0;
   out_1744740353242030214[79] = 0;
   out_1744740353242030214[80] = 0;
   out_1744740353242030214[81] = 0;
   out_1744740353242030214[82] = 0;
   out_1744740353242030214[83] = 0;
   out_1744740353242030214[84] = 0;
   out_1744740353242030214[85] = dt;
   out_1744740353242030214[86] = 0;
   out_1744740353242030214[87] = 0;
   out_1744740353242030214[88] = 0;
   out_1744740353242030214[89] = 0;
   out_1744740353242030214[90] = 0;
   out_1744740353242030214[91] = 0;
   out_1744740353242030214[92] = 0;
   out_1744740353242030214[93] = 0;
   out_1744740353242030214[94] = 0;
   out_1744740353242030214[95] = 1;
   out_1744740353242030214[96] = 0;
   out_1744740353242030214[97] = 0;
   out_1744740353242030214[98] = 0;
   out_1744740353242030214[99] = 0;
   out_1744740353242030214[100] = 0;
   out_1744740353242030214[101] = 0;
   out_1744740353242030214[102] = 0;
   out_1744740353242030214[103] = 0;
   out_1744740353242030214[104] = dt;
   out_1744740353242030214[105] = 0;
   out_1744740353242030214[106] = 0;
   out_1744740353242030214[107] = 0;
   out_1744740353242030214[108] = 0;
   out_1744740353242030214[109] = 0;
   out_1744740353242030214[110] = 0;
   out_1744740353242030214[111] = 0;
   out_1744740353242030214[112] = 0;
   out_1744740353242030214[113] = 0;
   out_1744740353242030214[114] = 1;
   out_1744740353242030214[115] = 0;
   out_1744740353242030214[116] = 0;
   out_1744740353242030214[117] = 0;
   out_1744740353242030214[118] = 0;
   out_1744740353242030214[119] = 0;
   out_1744740353242030214[120] = 0;
   out_1744740353242030214[121] = 0;
   out_1744740353242030214[122] = 0;
   out_1744740353242030214[123] = 0;
   out_1744740353242030214[124] = 0;
   out_1744740353242030214[125] = 0;
   out_1744740353242030214[126] = 0;
   out_1744740353242030214[127] = 0;
   out_1744740353242030214[128] = 0;
   out_1744740353242030214[129] = 0;
   out_1744740353242030214[130] = 0;
   out_1744740353242030214[131] = 0;
   out_1744740353242030214[132] = 0;
   out_1744740353242030214[133] = 1;
   out_1744740353242030214[134] = 0;
   out_1744740353242030214[135] = 0;
   out_1744740353242030214[136] = 0;
   out_1744740353242030214[137] = 0;
   out_1744740353242030214[138] = 0;
   out_1744740353242030214[139] = 0;
   out_1744740353242030214[140] = 0;
   out_1744740353242030214[141] = 0;
   out_1744740353242030214[142] = 0;
   out_1744740353242030214[143] = 0;
   out_1744740353242030214[144] = 0;
   out_1744740353242030214[145] = 0;
   out_1744740353242030214[146] = 0;
   out_1744740353242030214[147] = 0;
   out_1744740353242030214[148] = 0;
   out_1744740353242030214[149] = 0;
   out_1744740353242030214[150] = 0;
   out_1744740353242030214[151] = 0;
   out_1744740353242030214[152] = 1;
   out_1744740353242030214[153] = 0;
   out_1744740353242030214[154] = 0;
   out_1744740353242030214[155] = 0;
   out_1744740353242030214[156] = 0;
   out_1744740353242030214[157] = 0;
   out_1744740353242030214[158] = 0;
   out_1744740353242030214[159] = 0;
   out_1744740353242030214[160] = 0;
   out_1744740353242030214[161] = 0;
   out_1744740353242030214[162] = 0;
   out_1744740353242030214[163] = 0;
   out_1744740353242030214[164] = 0;
   out_1744740353242030214[165] = 0;
   out_1744740353242030214[166] = 0;
   out_1744740353242030214[167] = 0;
   out_1744740353242030214[168] = 0;
   out_1744740353242030214[169] = 0;
   out_1744740353242030214[170] = 0;
   out_1744740353242030214[171] = 1;
   out_1744740353242030214[172] = 0;
   out_1744740353242030214[173] = 0;
   out_1744740353242030214[174] = 0;
   out_1744740353242030214[175] = 0;
   out_1744740353242030214[176] = 0;
   out_1744740353242030214[177] = 0;
   out_1744740353242030214[178] = 0;
   out_1744740353242030214[179] = 0;
   out_1744740353242030214[180] = 0;
   out_1744740353242030214[181] = 0;
   out_1744740353242030214[182] = 0;
   out_1744740353242030214[183] = 0;
   out_1744740353242030214[184] = 0;
   out_1744740353242030214[185] = 0;
   out_1744740353242030214[186] = 0;
   out_1744740353242030214[187] = 0;
   out_1744740353242030214[188] = 0;
   out_1744740353242030214[189] = 0;
   out_1744740353242030214[190] = 1;
   out_1744740353242030214[191] = 0;
   out_1744740353242030214[192] = 0;
   out_1744740353242030214[193] = 0;
   out_1744740353242030214[194] = 0;
   out_1744740353242030214[195] = 0;
   out_1744740353242030214[196] = 0;
   out_1744740353242030214[197] = 0;
   out_1744740353242030214[198] = 0;
   out_1744740353242030214[199] = 0;
   out_1744740353242030214[200] = 0;
   out_1744740353242030214[201] = 0;
   out_1744740353242030214[202] = 0;
   out_1744740353242030214[203] = 0;
   out_1744740353242030214[204] = 0;
   out_1744740353242030214[205] = 0;
   out_1744740353242030214[206] = 0;
   out_1744740353242030214[207] = 0;
   out_1744740353242030214[208] = 0;
   out_1744740353242030214[209] = 1;
   out_1744740353242030214[210] = 0;
   out_1744740353242030214[211] = 0;
   out_1744740353242030214[212] = 0;
   out_1744740353242030214[213] = 0;
   out_1744740353242030214[214] = 0;
   out_1744740353242030214[215] = 0;
   out_1744740353242030214[216] = 0;
   out_1744740353242030214[217] = 0;
   out_1744740353242030214[218] = 0;
   out_1744740353242030214[219] = 0;
   out_1744740353242030214[220] = 0;
   out_1744740353242030214[221] = 0;
   out_1744740353242030214[222] = 0;
   out_1744740353242030214[223] = 0;
   out_1744740353242030214[224] = 0;
   out_1744740353242030214[225] = 0;
   out_1744740353242030214[226] = 0;
   out_1744740353242030214[227] = 0;
   out_1744740353242030214[228] = 1;
   out_1744740353242030214[229] = 0;
   out_1744740353242030214[230] = 0;
   out_1744740353242030214[231] = 0;
   out_1744740353242030214[232] = 0;
   out_1744740353242030214[233] = 0;
   out_1744740353242030214[234] = 0;
   out_1744740353242030214[235] = 0;
   out_1744740353242030214[236] = 0;
   out_1744740353242030214[237] = 0;
   out_1744740353242030214[238] = 0;
   out_1744740353242030214[239] = 0;
   out_1744740353242030214[240] = 0;
   out_1744740353242030214[241] = 0;
   out_1744740353242030214[242] = 0;
   out_1744740353242030214[243] = 0;
   out_1744740353242030214[244] = 0;
   out_1744740353242030214[245] = 0;
   out_1744740353242030214[246] = 0;
   out_1744740353242030214[247] = 1;
   out_1744740353242030214[248] = 0;
   out_1744740353242030214[249] = 0;
   out_1744740353242030214[250] = 0;
   out_1744740353242030214[251] = 0;
   out_1744740353242030214[252] = 0;
   out_1744740353242030214[253] = 0;
   out_1744740353242030214[254] = 0;
   out_1744740353242030214[255] = 0;
   out_1744740353242030214[256] = 0;
   out_1744740353242030214[257] = 0;
   out_1744740353242030214[258] = 0;
   out_1744740353242030214[259] = 0;
   out_1744740353242030214[260] = 0;
   out_1744740353242030214[261] = 0;
   out_1744740353242030214[262] = 0;
   out_1744740353242030214[263] = 0;
   out_1744740353242030214[264] = 0;
   out_1744740353242030214[265] = 0;
   out_1744740353242030214[266] = 1;
   out_1744740353242030214[267] = 0;
   out_1744740353242030214[268] = 0;
   out_1744740353242030214[269] = 0;
   out_1744740353242030214[270] = 0;
   out_1744740353242030214[271] = 0;
   out_1744740353242030214[272] = 0;
   out_1744740353242030214[273] = 0;
   out_1744740353242030214[274] = 0;
   out_1744740353242030214[275] = 0;
   out_1744740353242030214[276] = 0;
   out_1744740353242030214[277] = 0;
   out_1744740353242030214[278] = 0;
   out_1744740353242030214[279] = 0;
   out_1744740353242030214[280] = 0;
   out_1744740353242030214[281] = 0;
   out_1744740353242030214[282] = 0;
   out_1744740353242030214[283] = 0;
   out_1744740353242030214[284] = 0;
   out_1744740353242030214[285] = 1;
   out_1744740353242030214[286] = 0;
   out_1744740353242030214[287] = 0;
   out_1744740353242030214[288] = 0;
   out_1744740353242030214[289] = 0;
   out_1744740353242030214[290] = 0;
   out_1744740353242030214[291] = 0;
   out_1744740353242030214[292] = 0;
   out_1744740353242030214[293] = 0;
   out_1744740353242030214[294] = 0;
   out_1744740353242030214[295] = 0;
   out_1744740353242030214[296] = 0;
   out_1744740353242030214[297] = 0;
   out_1744740353242030214[298] = 0;
   out_1744740353242030214[299] = 0;
   out_1744740353242030214[300] = 0;
   out_1744740353242030214[301] = 0;
   out_1744740353242030214[302] = 0;
   out_1744740353242030214[303] = 0;
   out_1744740353242030214[304] = 1;
   out_1744740353242030214[305] = 0;
   out_1744740353242030214[306] = 0;
   out_1744740353242030214[307] = 0;
   out_1744740353242030214[308] = 0;
   out_1744740353242030214[309] = 0;
   out_1744740353242030214[310] = 0;
   out_1744740353242030214[311] = 0;
   out_1744740353242030214[312] = 0;
   out_1744740353242030214[313] = 0;
   out_1744740353242030214[314] = 0;
   out_1744740353242030214[315] = 0;
   out_1744740353242030214[316] = 0;
   out_1744740353242030214[317] = 0;
   out_1744740353242030214[318] = 0;
   out_1744740353242030214[319] = 0;
   out_1744740353242030214[320] = 0;
   out_1744740353242030214[321] = 0;
   out_1744740353242030214[322] = 0;
   out_1744740353242030214[323] = 1;
}
void h_4(double *state, double *unused, double *out_7606792522248218181) {
   out_7606792522248218181[0] = state[6] + state[9];
   out_7606792522248218181[1] = state[7] + state[10];
   out_7606792522248218181[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7319817457229209789) {
   out_7319817457229209789[0] = 0;
   out_7319817457229209789[1] = 0;
   out_7319817457229209789[2] = 0;
   out_7319817457229209789[3] = 0;
   out_7319817457229209789[4] = 0;
   out_7319817457229209789[5] = 0;
   out_7319817457229209789[6] = 1;
   out_7319817457229209789[7] = 0;
   out_7319817457229209789[8] = 0;
   out_7319817457229209789[9] = 1;
   out_7319817457229209789[10] = 0;
   out_7319817457229209789[11] = 0;
   out_7319817457229209789[12] = 0;
   out_7319817457229209789[13] = 0;
   out_7319817457229209789[14] = 0;
   out_7319817457229209789[15] = 0;
   out_7319817457229209789[16] = 0;
   out_7319817457229209789[17] = 0;
   out_7319817457229209789[18] = 0;
   out_7319817457229209789[19] = 0;
   out_7319817457229209789[20] = 0;
   out_7319817457229209789[21] = 0;
   out_7319817457229209789[22] = 0;
   out_7319817457229209789[23] = 0;
   out_7319817457229209789[24] = 0;
   out_7319817457229209789[25] = 1;
   out_7319817457229209789[26] = 0;
   out_7319817457229209789[27] = 0;
   out_7319817457229209789[28] = 1;
   out_7319817457229209789[29] = 0;
   out_7319817457229209789[30] = 0;
   out_7319817457229209789[31] = 0;
   out_7319817457229209789[32] = 0;
   out_7319817457229209789[33] = 0;
   out_7319817457229209789[34] = 0;
   out_7319817457229209789[35] = 0;
   out_7319817457229209789[36] = 0;
   out_7319817457229209789[37] = 0;
   out_7319817457229209789[38] = 0;
   out_7319817457229209789[39] = 0;
   out_7319817457229209789[40] = 0;
   out_7319817457229209789[41] = 0;
   out_7319817457229209789[42] = 0;
   out_7319817457229209789[43] = 0;
   out_7319817457229209789[44] = 1;
   out_7319817457229209789[45] = 0;
   out_7319817457229209789[46] = 0;
   out_7319817457229209789[47] = 1;
   out_7319817457229209789[48] = 0;
   out_7319817457229209789[49] = 0;
   out_7319817457229209789[50] = 0;
   out_7319817457229209789[51] = 0;
   out_7319817457229209789[52] = 0;
   out_7319817457229209789[53] = 0;
}
void h_10(double *state, double *unused, double *out_4286684140739978542) {
   out_4286684140739978542[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4286684140739978542[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4286684140739978542[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8309164383281707072) {
   out_8309164383281707072[0] = 0;
   out_8309164383281707072[1] = 9.8100000000000005*cos(state[1]);
   out_8309164383281707072[2] = 0;
   out_8309164383281707072[3] = 0;
   out_8309164383281707072[4] = -state[8];
   out_8309164383281707072[5] = state[7];
   out_8309164383281707072[6] = 0;
   out_8309164383281707072[7] = state[5];
   out_8309164383281707072[8] = -state[4];
   out_8309164383281707072[9] = 0;
   out_8309164383281707072[10] = 0;
   out_8309164383281707072[11] = 0;
   out_8309164383281707072[12] = 1;
   out_8309164383281707072[13] = 0;
   out_8309164383281707072[14] = 0;
   out_8309164383281707072[15] = 1;
   out_8309164383281707072[16] = 0;
   out_8309164383281707072[17] = 0;
   out_8309164383281707072[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8309164383281707072[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8309164383281707072[20] = 0;
   out_8309164383281707072[21] = state[8];
   out_8309164383281707072[22] = 0;
   out_8309164383281707072[23] = -state[6];
   out_8309164383281707072[24] = -state[5];
   out_8309164383281707072[25] = 0;
   out_8309164383281707072[26] = state[3];
   out_8309164383281707072[27] = 0;
   out_8309164383281707072[28] = 0;
   out_8309164383281707072[29] = 0;
   out_8309164383281707072[30] = 0;
   out_8309164383281707072[31] = 1;
   out_8309164383281707072[32] = 0;
   out_8309164383281707072[33] = 0;
   out_8309164383281707072[34] = 1;
   out_8309164383281707072[35] = 0;
   out_8309164383281707072[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8309164383281707072[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8309164383281707072[38] = 0;
   out_8309164383281707072[39] = -state[7];
   out_8309164383281707072[40] = state[6];
   out_8309164383281707072[41] = 0;
   out_8309164383281707072[42] = state[4];
   out_8309164383281707072[43] = -state[3];
   out_8309164383281707072[44] = 0;
   out_8309164383281707072[45] = 0;
   out_8309164383281707072[46] = 0;
   out_8309164383281707072[47] = 0;
   out_8309164383281707072[48] = 0;
   out_8309164383281707072[49] = 0;
   out_8309164383281707072[50] = 1;
   out_8309164383281707072[51] = 0;
   out_8309164383281707072[52] = 0;
   out_8309164383281707072[53] = 1;
}
void h_13(double *state, double *unused, double *out_6874396991983169747) {
   out_6874396991983169747[0] = state[3];
   out_6874396991983169747[1] = state[4];
   out_6874396991983169747[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4107543631896876988) {
   out_4107543631896876988[0] = 0;
   out_4107543631896876988[1] = 0;
   out_4107543631896876988[2] = 0;
   out_4107543631896876988[3] = 1;
   out_4107543631896876988[4] = 0;
   out_4107543631896876988[5] = 0;
   out_4107543631896876988[6] = 0;
   out_4107543631896876988[7] = 0;
   out_4107543631896876988[8] = 0;
   out_4107543631896876988[9] = 0;
   out_4107543631896876988[10] = 0;
   out_4107543631896876988[11] = 0;
   out_4107543631896876988[12] = 0;
   out_4107543631896876988[13] = 0;
   out_4107543631896876988[14] = 0;
   out_4107543631896876988[15] = 0;
   out_4107543631896876988[16] = 0;
   out_4107543631896876988[17] = 0;
   out_4107543631896876988[18] = 0;
   out_4107543631896876988[19] = 0;
   out_4107543631896876988[20] = 0;
   out_4107543631896876988[21] = 0;
   out_4107543631896876988[22] = 1;
   out_4107543631896876988[23] = 0;
   out_4107543631896876988[24] = 0;
   out_4107543631896876988[25] = 0;
   out_4107543631896876988[26] = 0;
   out_4107543631896876988[27] = 0;
   out_4107543631896876988[28] = 0;
   out_4107543631896876988[29] = 0;
   out_4107543631896876988[30] = 0;
   out_4107543631896876988[31] = 0;
   out_4107543631896876988[32] = 0;
   out_4107543631896876988[33] = 0;
   out_4107543631896876988[34] = 0;
   out_4107543631896876988[35] = 0;
   out_4107543631896876988[36] = 0;
   out_4107543631896876988[37] = 0;
   out_4107543631896876988[38] = 0;
   out_4107543631896876988[39] = 0;
   out_4107543631896876988[40] = 0;
   out_4107543631896876988[41] = 1;
   out_4107543631896876988[42] = 0;
   out_4107543631896876988[43] = 0;
   out_4107543631896876988[44] = 0;
   out_4107543631896876988[45] = 0;
   out_4107543631896876988[46] = 0;
   out_4107543631896876988[47] = 0;
   out_4107543631896876988[48] = 0;
   out_4107543631896876988[49] = 0;
   out_4107543631896876988[50] = 0;
   out_4107543631896876988[51] = 0;
   out_4107543631896876988[52] = 0;
   out_4107543631896876988[53] = 0;
}
void h_14(double *state, double *unused, double *out_5302656954249581116) {
   out_5302656954249581116[0] = state[6];
   out_5302656954249581116[1] = state[7];
   out_5302656954249581116[2] = state[8];
}
void H_14(double *state, double *unused, double *out_3645780801200601403) {
   out_3645780801200601403[0] = 0;
   out_3645780801200601403[1] = 0;
   out_3645780801200601403[2] = 0;
   out_3645780801200601403[3] = 0;
   out_3645780801200601403[4] = 0;
   out_3645780801200601403[5] = 0;
   out_3645780801200601403[6] = 1;
   out_3645780801200601403[7] = 0;
   out_3645780801200601403[8] = 0;
   out_3645780801200601403[9] = 0;
   out_3645780801200601403[10] = 0;
   out_3645780801200601403[11] = 0;
   out_3645780801200601403[12] = 0;
   out_3645780801200601403[13] = 0;
   out_3645780801200601403[14] = 0;
   out_3645780801200601403[15] = 0;
   out_3645780801200601403[16] = 0;
   out_3645780801200601403[17] = 0;
   out_3645780801200601403[18] = 0;
   out_3645780801200601403[19] = 0;
   out_3645780801200601403[20] = 0;
   out_3645780801200601403[21] = 0;
   out_3645780801200601403[22] = 0;
   out_3645780801200601403[23] = 0;
   out_3645780801200601403[24] = 0;
   out_3645780801200601403[25] = 1;
   out_3645780801200601403[26] = 0;
   out_3645780801200601403[27] = 0;
   out_3645780801200601403[28] = 0;
   out_3645780801200601403[29] = 0;
   out_3645780801200601403[30] = 0;
   out_3645780801200601403[31] = 0;
   out_3645780801200601403[32] = 0;
   out_3645780801200601403[33] = 0;
   out_3645780801200601403[34] = 0;
   out_3645780801200601403[35] = 0;
   out_3645780801200601403[36] = 0;
   out_3645780801200601403[37] = 0;
   out_3645780801200601403[38] = 0;
   out_3645780801200601403[39] = 0;
   out_3645780801200601403[40] = 0;
   out_3645780801200601403[41] = 0;
   out_3645780801200601403[42] = 0;
   out_3645780801200601403[43] = 0;
   out_3645780801200601403[44] = 1;
   out_3645780801200601403[45] = 0;
   out_3645780801200601403[46] = 0;
   out_3645780801200601403[47] = 0;
   out_3645780801200601403[48] = 0;
   out_3645780801200601403[49] = 0;
   out_3645780801200601403[50] = 0;
   out_3645780801200601403[51] = 0;
   out_3645780801200601403[52] = 0;
   out_3645780801200601403[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_6426509192756067379) {
  err_fun(nom_x, delta_x, out_6426509192756067379);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5214252381291572998) {
  inv_err_fun(nom_x, true_x, out_5214252381291572998);
}
void pose_H_mod_fun(double *state, double *out_5974408231441261092) {
  H_mod_fun(state, out_5974408231441261092);
}
void pose_f_fun(double *state, double dt, double *out_1262789008729268832) {
  f_fun(state,  dt, out_1262789008729268832);
}
void pose_F_fun(double *state, double dt, double *out_1744740353242030214) {
  F_fun(state,  dt, out_1744740353242030214);
}
void pose_h_4(double *state, double *unused, double *out_7606792522248218181) {
  h_4(state, unused, out_7606792522248218181);
}
void pose_H_4(double *state, double *unused, double *out_7319817457229209789) {
  H_4(state, unused, out_7319817457229209789);
}
void pose_h_10(double *state, double *unused, double *out_4286684140739978542) {
  h_10(state, unused, out_4286684140739978542);
}
void pose_H_10(double *state, double *unused, double *out_8309164383281707072) {
  H_10(state, unused, out_8309164383281707072);
}
void pose_h_13(double *state, double *unused, double *out_6874396991983169747) {
  h_13(state, unused, out_6874396991983169747);
}
void pose_H_13(double *state, double *unused, double *out_4107543631896876988) {
  H_13(state, unused, out_4107543631896876988);
}
void pose_h_14(double *state, double *unused, double *out_5302656954249581116) {
  h_14(state, unused, out_5302656954249581116);
}
void pose_H_14(double *state, double *unused, double *out_3645780801200601403) {
  H_14(state, unused, out_3645780801200601403);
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
