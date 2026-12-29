#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_2235662650723582748);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_785238823533427952);
void car_H_mod_fun(double *state, double *out_4996655589920389343);
void car_f_fun(double *state, double dt, double *out_7976149289513751463);
void car_F_fun(double *state, double dt, double *out_4972552267002479640);
void car_h_25(double *state, double *unused, double *out_7420865776353456960);
void car_H_25(double *state, double *unused, double *out_8546396658604497433);
void car_h_24(double *state, double *unused, double *out_3951453951215626272);
void car_H_24(double *state, double *unused, double *out_3699314735253892757);
void car_h_30(double *state, double *unused, double *out_3783416248099434610);
void car_H_30(double *state, double *unused, double *out_5372651084977445985);
void car_h_26(double *state, double *unused, double *out_3651727186329266203);
void car_H_26(double *state, double *unused, double *out_6158844096230997959);
void car_h_27(double *state, double *unused, double *out_5695328526499603494);
void car_H_27(double *state, double *unused, double *out_7596245156161389202);
void car_h_29(double *state, double *unused, double *out_1075506699850747442);
void car_H_29(double *state, double *unused, double *out_5882882429291838169);
void car_h_28(double *state, double *unused, double *out_7606525484094300585);
void car_H_28(double *state, double *unused, double *out_7846512700857164420);
void car_h_31(double *state, double *unused, double *out_8456920515659430290);
void car_H_31(double *state, double *unused, double *out_5532635993997646483);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}