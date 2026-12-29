#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_2235662650723582748) {
   out_2235662650723582748[0] = delta_x[0] + nom_x[0];
   out_2235662650723582748[1] = delta_x[1] + nom_x[1];
   out_2235662650723582748[2] = delta_x[2] + nom_x[2];
   out_2235662650723582748[3] = delta_x[3] + nom_x[3];
   out_2235662650723582748[4] = delta_x[4] + nom_x[4];
   out_2235662650723582748[5] = delta_x[5] + nom_x[5];
   out_2235662650723582748[6] = delta_x[6] + nom_x[6];
   out_2235662650723582748[7] = delta_x[7] + nom_x[7];
   out_2235662650723582748[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_785238823533427952) {
   out_785238823533427952[0] = -nom_x[0] + true_x[0];
   out_785238823533427952[1] = -nom_x[1] + true_x[1];
   out_785238823533427952[2] = -nom_x[2] + true_x[2];
   out_785238823533427952[3] = -nom_x[3] + true_x[3];
   out_785238823533427952[4] = -nom_x[4] + true_x[4];
   out_785238823533427952[5] = -nom_x[5] + true_x[5];
   out_785238823533427952[6] = -nom_x[6] + true_x[6];
   out_785238823533427952[7] = -nom_x[7] + true_x[7];
   out_785238823533427952[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4996655589920389343) {
   out_4996655589920389343[0] = 1.0;
   out_4996655589920389343[1] = 0.0;
   out_4996655589920389343[2] = 0.0;
   out_4996655589920389343[3] = 0.0;
   out_4996655589920389343[4] = 0.0;
   out_4996655589920389343[5] = 0.0;
   out_4996655589920389343[6] = 0.0;
   out_4996655589920389343[7] = 0.0;
   out_4996655589920389343[8] = 0.0;
   out_4996655589920389343[9] = 0.0;
   out_4996655589920389343[10] = 1.0;
   out_4996655589920389343[11] = 0.0;
   out_4996655589920389343[12] = 0.0;
   out_4996655589920389343[13] = 0.0;
   out_4996655589920389343[14] = 0.0;
   out_4996655589920389343[15] = 0.0;
   out_4996655589920389343[16] = 0.0;
   out_4996655589920389343[17] = 0.0;
   out_4996655589920389343[18] = 0.0;
   out_4996655589920389343[19] = 0.0;
   out_4996655589920389343[20] = 1.0;
   out_4996655589920389343[21] = 0.0;
   out_4996655589920389343[22] = 0.0;
   out_4996655589920389343[23] = 0.0;
   out_4996655589920389343[24] = 0.0;
   out_4996655589920389343[25] = 0.0;
   out_4996655589920389343[26] = 0.0;
   out_4996655589920389343[27] = 0.0;
   out_4996655589920389343[28] = 0.0;
   out_4996655589920389343[29] = 0.0;
   out_4996655589920389343[30] = 1.0;
   out_4996655589920389343[31] = 0.0;
   out_4996655589920389343[32] = 0.0;
   out_4996655589920389343[33] = 0.0;
   out_4996655589920389343[34] = 0.0;
   out_4996655589920389343[35] = 0.0;
   out_4996655589920389343[36] = 0.0;
   out_4996655589920389343[37] = 0.0;
   out_4996655589920389343[38] = 0.0;
   out_4996655589920389343[39] = 0.0;
   out_4996655589920389343[40] = 1.0;
   out_4996655589920389343[41] = 0.0;
   out_4996655589920389343[42] = 0.0;
   out_4996655589920389343[43] = 0.0;
   out_4996655589920389343[44] = 0.0;
   out_4996655589920389343[45] = 0.0;
   out_4996655589920389343[46] = 0.0;
   out_4996655589920389343[47] = 0.0;
   out_4996655589920389343[48] = 0.0;
   out_4996655589920389343[49] = 0.0;
   out_4996655589920389343[50] = 1.0;
   out_4996655589920389343[51] = 0.0;
   out_4996655589920389343[52] = 0.0;
   out_4996655589920389343[53] = 0.0;
   out_4996655589920389343[54] = 0.0;
   out_4996655589920389343[55] = 0.0;
   out_4996655589920389343[56] = 0.0;
   out_4996655589920389343[57] = 0.0;
   out_4996655589920389343[58] = 0.0;
   out_4996655589920389343[59] = 0.0;
   out_4996655589920389343[60] = 1.0;
   out_4996655589920389343[61] = 0.0;
   out_4996655589920389343[62] = 0.0;
   out_4996655589920389343[63] = 0.0;
   out_4996655589920389343[64] = 0.0;
   out_4996655589920389343[65] = 0.0;
   out_4996655589920389343[66] = 0.0;
   out_4996655589920389343[67] = 0.0;
   out_4996655589920389343[68] = 0.0;
   out_4996655589920389343[69] = 0.0;
   out_4996655589920389343[70] = 1.0;
   out_4996655589920389343[71] = 0.0;
   out_4996655589920389343[72] = 0.0;
   out_4996655589920389343[73] = 0.0;
   out_4996655589920389343[74] = 0.0;
   out_4996655589920389343[75] = 0.0;
   out_4996655589920389343[76] = 0.0;
   out_4996655589920389343[77] = 0.0;
   out_4996655589920389343[78] = 0.0;
   out_4996655589920389343[79] = 0.0;
   out_4996655589920389343[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_7976149289513751463) {
   out_7976149289513751463[0] = state[0];
   out_7976149289513751463[1] = state[1];
   out_7976149289513751463[2] = state[2];
   out_7976149289513751463[3] = state[3];
   out_7976149289513751463[4] = state[4];
   out_7976149289513751463[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_7976149289513751463[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_7976149289513751463[7] = state[7];
   out_7976149289513751463[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4972552267002479640) {
   out_4972552267002479640[0] = 1;
   out_4972552267002479640[1] = 0;
   out_4972552267002479640[2] = 0;
   out_4972552267002479640[3] = 0;
   out_4972552267002479640[4] = 0;
   out_4972552267002479640[5] = 0;
   out_4972552267002479640[6] = 0;
   out_4972552267002479640[7] = 0;
   out_4972552267002479640[8] = 0;
   out_4972552267002479640[9] = 0;
   out_4972552267002479640[10] = 1;
   out_4972552267002479640[11] = 0;
   out_4972552267002479640[12] = 0;
   out_4972552267002479640[13] = 0;
   out_4972552267002479640[14] = 0;
   out_4972552267002479640[15] = 0;
   out_4972552267002479640[16] = 0;
   out_4972552267002479640[17] = 0;
   out_4972552267002479640[18] = 0;
   out_4972552267002479640[19] = 0;
   out_4972552267002479640[20] = 1;
   out_4972552267002479640[21] = 0;
   out_4972552267002479640[22] = 0;
   out_4972552267002479640[23] = 0;
   out_4972552267002479640[24] = 0;
   out_4972552267002479640[25] = 0;
   out_4972552267002479640[26] = 0;
   out_4972552267002479640[27] = 0;
   out_4972552267002479640[28] = 0;
   out_4972552267002479640[29] = 0;
   out_4972552267002479640[30] = 1;
   out_4972552267002479640[31] = 0;
   out_4972552267002479640[32] = 0;
   out_4972552267002479640[33] = 0;
   out_4972552267002479640[34] = 0;
   out_4972552267002479640[35] = 0;
   out_4972552267002479640[36] = 0;
   out_4972552267002479640[37] = 0;
   out_4972552267002479640[38] = 0;
   out_4972552267002479640[39] = 0;
   out_4972552267002479640[40] = 1;
   out_4972552267002479640[41] = 0;
   out_4972552267002479640[42] = 0;
   out_4972552267002479640[43] = 0;
   out_4972552267002479640[44] = 0;
   out_4972552267002479640[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4972552267002479640[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4972552267002479640[47] = -dt*stiffness_front*state[0]/state[1];
   out_4972552267002479640[48] = -dt*stiffness_front*state[0]/state[1];
   out_4972552267002479640[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4972552267002479640[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4972552267002479640[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4972552267002479640[52] = dt*stiffness_front*state[0]/state[1];
   out_4972552267002479640[53] = -9.8100000000000005*dt;
   out_4972552267002479640[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4972552267002479640[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4972552267002479640[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4972552267002479640[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4972552267002479640[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4972552267002479640[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4972552267002479640[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4972552267002479640[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4972552267002479640[62] = 0;
   out_4972552267002479640[63] = 0;
   out_4972552267002479640[64] = 0;
   out_4972552267002479640[65] = 0;
   out_4972552267002479640[66] = 0;
   out_4972552267002479640[67] = 0;
   out_4972552267002479640[68] = 0;
   out_4972552267002479640[69] = 0;
   out_4972552267002479640[70] = 1;
   out_4972552267002479640[71] = 0;
   out_4972552267002479640[72] = 0;
   out_4972552267002479640[73] = 0;
   out_4972552267002479640[74] = 0;
   out_4972552267002479640[75] = 0;
   out_4972552267002479640[76] = 0;
   out_4972552267002479640[77] = 0;
   out_4972552267002479640[78] = 0;
   out_4972552267002479640[79] = 0;
   out_4972552267002479640[80] = 1;
}
void h_25(double *state, double *unused, double *out_7420865776353456960) {
   out_7420865776353456960[0] = state[6];
}
void H_25(double *state, double *unused, double *out_8546396658604497433) {
   out_8546396658604497433[0] = 0;
   out_8546396658604497433[1] = 0;
   out_8546396658604497433[2] = 0;
   out_8546396658604497433[3] = 0;
   out_8546396658604497433[4] = 0;
   out_8546396658604497433[5] = 0;
   out_8546396658604497433[6] = 1;
   out_8546396658604497433[7] = 0;
   out_8546396658604497433[8] = 0;
}
void h_24(double *state, double *unused, double *out_3951453951215626272) {
   out_3951453951215626272[0] = state[4];
   out_3951453951215626272[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3699314735253892757) {
   out_3699314735253892757[0] = 0;
   out_3699314735253892757[1] = 0;
   out_3699314735253892757[2] = 0;
   out_3699314735253892757[3] = 0;
   out_3699314735253892757[4] = 1;
   out_3699314735253892757[5] = 0;
   out_3699314735253892757[6] = 0;
   out_3699314735253892757[7] = 0;
   out_3699314735253892757[8] = 0;
   out_3699314735253892757[9] = 0;
   out_3699314735253892757[10] = 0;
   out_3699314735253892757[11] = 0;
   out_3699314735253892757[12] = 0;
   out_3699314735253892757[13] = 0;
   out_3699314735253892757[14] = 1;
   out_3699314735253892757[15] = 0;
   out_3699314735253892757[16] = 0;
   out_3699314735253892757[17] = 0;
}
void h_30(double *state, double *unused, double *out_3783416248099434610) {
   out_3783416248099434610[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5372651084977445985) {
   out_5372651084977445985[0] = 0;
   out_5372651084977445985[1] = 0;
   out_5372651084977445985[2] = 0;
   out_5372651084977445985[3] = 0;
   out_5372651084977445985[4] = 1;
   out_5372651084977445985[5] = 0;
   out_5372651084977445985[6] = 0;
   out_5372651084977445985[7] = 0;
   out_5372651084977445985[8] = 0;
}
void h_26(double *state, double *unused, double *out_3651727186329266203) {
   out_3651727186329266203[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6158844096230997959) {
   out_6158844096230997959[0] = 0;
   out_6158844096230997959[1] = 0;
   out_6158844096230997959[2] = 0;
   out_6158844096230997959[3] = 0;
   out_6158844096230997959[4] = 0;
   out_6158844096230997959[5] = 0;
   out_6158844096230997959[6] = 0;
   out_6158844096230997959[7] = 1;
   out_6158844096230997959[8] = 0;
}
void h_27(double *state, double *unused, double *out_5695328526499603494) {
   out_5695328526499603494[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7596245156161389202) {
   out_7596245156161389202[0] = 0;
   out_7596245156161389202[1] = 0;
   out_7596245156161389202[2] = 0;
   out_7596245156161389202[3] = 1;
   out_7596245156161389202[4] = 0;
   out_7596245156161389202[5] = 0;
   out_7596245156161389202[6] = 0;
   out_7596245156161389202[7] = 0;
   out_7596245156161389202[8] = 0;
}
void h_29(double *state, double *unused, double *out_1075506699850747442) {
   out_1075506699850747442[0] = state[1];
}
void H_29(double *state, double *unused, double *out_5882882429291838169) {
   out_5882882429291838169[0] = 0;
   out_5882882429291838169[1] = 1;
   out_5882882429291838169[2] = 0;
   out_5882882429291838169[3] = 0;
   out_5882882429291838169[4] = 0;
   out_5882882429291838169[5] = 0;
   out_5882882429291838169[6] = 0;
   out_5882882429291838169[7] = 0;
   out_5882882429291838169[8] = 0;
}
void h_28(double *state, double *unused, double *out_7606525484094300585) {
   out_7606525484094300585[0] = state[0];
}
void H_28(double *state, double *unused, double *out_7846512700857164420) {
   out_7846512700857164420[0] = 1;
   out_7846512700857164420[1] = 0;
   out_7846512700857164420[2] = 0;
   out_7846512700857164420[3] = 0;
   out_7846512700857164420[4] = 0;
   out_7846512700857164420[5] = 0;
   out_7846512700857164420[6] = 0;
   out_7846512700857164420[7] = 0;
   out_7846512700857164420[8] = 0;
}
void h_31(double *state, double *unused, double *out_8456920515659430290) {
   out_8456920515659430290[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5532635993997646483) {
   out_5532635993997646483[0] = 0;
   out_5532635993997646483[1] = 0;
   out_5532635993997646483[2] = 0;
   out_5532635993997646483[3] = 0;
   out_5532635993997646483[4] = 0;
   out_5532635993997646483[5] = 0;
   out_5532635993997646483[6] = 0;
   out_5532635993997646483[7] = 0;
   out_5532635993997646483[8] = 1;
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

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_2235662650723582748) {
  err_fun(nom_x, delta_x, out_2235662650723582748);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_785238823533427952) {
  inv_err_fun(nom_x, true_x, out_785238823533427952);
}
void car_H_mod_fun(double *state, double *out_4996655589920389343) {
  H_mod_fun(state, out_4996655589920389343);
}
void car_f_fun(double *state, double dt, double *out_7976149289513751463) {
  f_fun(state,  dt, out_7976149289513751463);
}
void car_F_fun(double *state, double dt, double *out_4972552267002479640) {
  F_fun(state,  dt, out_4972552267002479640);
}
void car_h_25(double *state, double *unused, double *out_7420865776353456960) {
  h_25(state, unused, out_7420865776353456960);
}
void car_H_25(double *state, double *unused, double *out_8546396658604497433) {
  H_25(state, unused, out_8546396658604497433);
}
void car_h_24(double *state, double *unused, double *out_3951453951215626272) {
  h_24(state, unused, out_3951453951215626272);
}
void car_H_24(double *state, double *unused, double *out_3699314735253892757) {
  H_24(state, unused, out_3699314735253892757);
}
void car_h_30(double *state, double *unused, double *out_3783416248099434610) {
  h_30(state, unused, out_3783416248099434610);
}
void car_H_30(double *state, double *unused, double *out_5372651084977445985) {
  H_30(state, unused, out_5372651084977445985);
}
void car_h_26(double *state, double *unused, double *out_3651727186329266203) {
  h_26(state, unused, out_3651727186329266203);
}
void car_H_26(double *state, double *unused, double *out_6158844096230997959) {
  H_26(state, unused, out_6158844096230997959);
}
void car_h_27(double *state, double *unused, double *out_5695328526499603494) {
  h_27(state, unused, out_5695328526499603494);
}
void car_H_27(double *state, double *unused, double *out_7596245156161389202) {
  H_27(state, unused, out_7596245156161389202);
}
void car_h_29(double *state, double *unused, double *out_1075506699850747442) {
  h_29(state, unused, out_1075506699850747442);
}
void car_H_29(double *state, double *unused, double *out_5882882429291838169) {
  H_29(state, unused, out_5882882429291838169);
}
void car_h_28(double *state, double *unused, double *out_7606525484094300585) {
  h_28(state, unused, out_7606525484094300585);
}
void car_H_28(double *state, double *unused, double *out_7846512700857164420) {
  H_28(state, unused, out_7846512700857164420);
}
void car_h_31(double *state, double *unused, double *out_8456920515659430290) {
  h_31(state, unused, out_8456920515659430290);
}
void car_H_31(double *state, double *unused, double *out_5532635993997646483) {
  H_31(state, unused, out_5532635993997646483);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
