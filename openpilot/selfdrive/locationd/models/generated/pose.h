#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6426509192756067379);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5214252381291572998);
void pose_H_mod_fun(double *state, double *out_5974408231441261092);
void pose_f_fun(double *state, double dt, double *out_1262789008729268832);
void pose_F_fun(double *state, double dt, double *out_1744740353242030214);
void pose_h_4(double *state, double *unused, double *out_7606792522248218181);
void pose_H_4(double *state, double *unused, double *out_7319817457229209789);
void pose_h_10(double *state, double *unused, double *out_4286684140739978542);
void pose_H_10(double *state, double *unused, double *out_8309164383281707072);
void pose_h_13(double *state, double *unused, double *out_6874396991983169747);
void pose_H_13(double *state, double *unused, double *out_4107543631896876988);
void pose_h_14(double *state, double *unused, double *out_5302656954249581116);
void pose_H_14(double *state, double *unused, double *out_3645780801200601403);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}