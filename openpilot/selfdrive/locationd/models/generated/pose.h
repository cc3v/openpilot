#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6914093874610791025);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1865911222208342411);
void pose_H_mod_fun(double *state, double *out_4638829646570817692);
void pose_f_fun(double *state, double dt, double *out_8423527528664654392);
void pose_F_fun(double *state, double dt, double *out_5019431801974944651);
void pose_h_4(double *state, double *unused, double *out_7192343241669034615);
void pose_H_4(double *state, double *unused, double *out_867022436726910120);
void pose_h_10(double *state, double *unused, double *out_3224371044584597979);
void pose_H_10(double *state, double *unused, double *out_7508552770560243540);
void pose_h_13(double *state, double *unused, double *out_2287044983133942451);
void pose_H_13(double *state, double *unused, double *out_4700777900029434144);
void pose_h_14(double *state, double *unused, double *out_3617394312511354333);
void pose_H_14(double *state, double *unused, double *out_3949810869022282416);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}