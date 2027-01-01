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
void car_err_fun(double *nom_x, double *delta_x, double *out_5685699099789189329);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8297745826064505586);
void car_H_mod_fun(double *state, double *out_4159206022365713214);
void car_f_fun(double *state, double dt, double *out_6336000373016609939);
void car_F_fun(double *state, double dt, double *out_44119932762400040);
void car_h_25(double *state, double *unused, double *out_6485598065648488876);
void car_H_25(double *state, double *unused, double *out_5094349825431601165);
void car_h_24(double *state, double *unused, double *out_3840327759673094750);
void car_H_24(double *state, double *unused, double *out_7320057609410469727);
void car_h_30(double *state, double *unused, double *out_7466594280127437827);
void car_H_30(double *state, double *unused, double *out_6435703906786333696);
void car_h_26(double *state, double *unused, double *out_5978476525921268144);
void car_H_26(double *state, double *unused, double *out_1352846506557544941);
void car_h_27(double *state, double *unused, double *out_3448812014204156191);
void car_H_27(double *state, double *unused, double *out_8610467218586758607);
void car_h_29(double *state, double *unused, double *out_8410104133029100262);
void car_H_29(double *state, double *unused, double *out_5925472562471941512);
void car_h_28(double *state, double *unused, double *out_4052127898880633708);
void car_H_28(double *state, double *unused, double *out_7438872494168079530);
void car_h_31(double *state, double *unused, double *out_5190310781710711804);
void car_H_31(double *state, double *unused, double *out_5124995787308561593);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}