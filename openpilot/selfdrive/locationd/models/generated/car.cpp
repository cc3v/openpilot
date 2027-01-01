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
void err_fun(double *nom_x, double *delta_x, double *out_5685699099789189329) {
   out_5685699099789189329[0] = delta_x[0] + nom_x[0];
   out_5685699099789189329[1] = delta_x[1] + nom_x[1];
   out_5685699099789189329[2] = delta_x[2] + nom_x[2];
   out_5685699099789189329[3] = delta_x[3] + nom_x[3];
   out_5685699099789189329[4] = delta_x[4] + nom_x[4];
   out_5685699099789189329[5] = delta_x[5] + nom_x[5];
   out_5685699099789189329[6] = delta_x[6] + nom_x[6];
   out_5685699099789189329[7] = delta_x[7] + nom_x[7];
   out_5685699099789189329[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8297745826064505586) {
   out_8297745826064505586[0] = -nom_x[0] + true_x[0];
   out_8297745826064505586[1] = -nom_x[1] + true_x[1];
   out_8297745826064505586[2] = -nom_x[2] + true_x[2];
   out_8297745826064505586[3] = -nom_x[3] + true_x[3];
   out_8297745826064505586[4] = -nom_x[4] + true_x[4];
   out_8297745826064505586[5] = -nom_x[5] + true_x[5];
   out_8297745826064505586[6] = -nom_x[6] + true_x[6];
   out_8297745826064505586[7] = -nom_x[7] + true_x[7];
   out_8297745826064505586[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4159206022365713214) {
   out_4159206022365713214[0] = 1.0;
   out_4159206022365713214[1] = 0.0;
   out_4159206022365713214[2] = 0.0;
   out_4159206022365713214[3] = 0.0;
   out_4159206022365713214[4] = 0.0;
   out_4159206022365713214[5] = 0.0;
   out_4159206022365713214[6] = 0.0;
   out_4159206022365713214[7] = 0.0;
   out_4159206022365713214[8] = 0.0;
   out_4159206022365713214[9] = 0.0;
   out_4159206022365713214[10] = 1.0;
   out_4159206022365713214[11] = 0.0;
   out_4159206022365713214[12] = 0.0;
   out_4159206022365713214[13] = 0.0;
   out_4159206022365713214[14] = 0.0;
   out_4159206022365713214[15] = 0.0;
   out_4159206022365713214[16] = 0.0;
   out_4159206022365713214[17] = 0.0;
   out_4159206022365713214[18] = 0.0;
   out_4159206022365713214[19] = 0.0;
   out_4159206022365713214[20] = 1.0;
   out_4159206022365713214[21] = 0.0;
   out_4159206022365713214[22] = 0.0;
   out_4159206022365713214[23] = 0.0;
   out_4159206022365713214[24] = 0.0;
   out_4159206022365713214[25] = 0.0;
   out_4159206022365713214[26] = 0.0;
   out_4159206022365713214[27] = 0.0;
   out_4159206022365713214[28] = 0.0;
   out_4159206022365713214[29] = 0.0;
   out_4159206022365713214[30] = 1.0;
   out_4159206022365713214[31] = 0.0;
   out_4159206022365713214[32] = 0.0;
   out_4159206022365713214[33] = 0.0;
   out_4159206022365713214[34] = 0.0;
   out_4159206022365713214[35] = 0.0;
   out_4159206022365713214[36] = 0.0;
   out_4159206022365713214[37] = 0.0;
   out_4159206022365713214[38] = 0.0;
   out_4159206022365713214[39] = 0.0;
   out_4159206022365713214[40] = 1.0;
   out_4159206022365713214[41] = 0.0;
   out_4159206022365713214[42] = 0.0;
   out_4159206022365713214[43] = 0.0;
   out_4159206022365713214[44] = 0.0;
   out_4159206022365713214[45] = 0.0;
   out_4159206022365713214[46] = 0.0;
   out_4159206022365713214[47] = 0.0;
   out_4159206022365713214[48] = 0.0;
   out_4159206022365713214[49] = 0.0;
   out_4159206022365713214[50] = 1.0;
   out_4159206022365713214[51] = 0.0;
   out_4159206022365713214[52] = 0.0;
   out_4159206022365713214[53] = 0.0;
   out_4159206022365713214[54] = 0.0;
   out_4159206022365713214[55] = 0.0;
   out_4159206022365713214[56] = 0.0;
   out_4159206022365713214[57] = 0.0;
   out_4159206022365713214[58] = 0.0;
   out_4159206022365713214[59] = 0.0;
   out_4159206022365713214[60] = 1.0;
   out_4159206022365713214[61] = 0.0;
   out_4159206022365713214[62] = 0.0;
   out_4159206022365713214[63] = 0.0;
   out_4159206022365713214[64] = 0.0;
   out_4159206022365713214[65] = 0.0;
   out_4159206022365713214[66] = 0.0;
   out_4159206022365713214[67] = 0.0;
   out_4159206022365713214[68] = 0.0;
   out_4159206022365713214[69] = 0.0;
   out_4159206022365713214[70] = 1.0;
   out_4159206022365713214[71] = 0.0;
   out_4159206022365713214[72] = 0.0;
   out_4159206022365713214[73] = 0.0;
   out_4159206022365713214[74] = 0.0;
   out_4159206022365713214[75] = 0.0;
   out_4159206022365713214[76] = 0.0;
   out_4159206022365713214[77] = 0.0;
   out_4159206022365713214[78] = 0.0;
   out_4159206022365713214[79] = 0.0;
   out_4159206022365713214[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6336000373016609939) {
   out_6336000373016609939[0] = state[0];
   out_6336000373016609939[1] = state[1];
   out_6336000373016609939[2] = state[2];
   out_6336000373016609939[3] = state[3];
   out_6336000373016609939[4] = state[4];
   out_6336000373016609939[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6336000373016609939[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6336000373016609939[7] = state[7];
   out_6336000373016609939[8] = state[8];
}
void F_fun(double *state, double dt, double *out_44119932762400040) {
   out_44119932762400040[0] = 1;
   out_44119932762400040[1] = 0;
   out_44119932762400040[2] = 0;
   out_44119932762400040[3] = 0;
   out_44119932762400040[4] = 0;
   out_44119932762400040[5] = 0;
   out_44119932762400040[6] = 0;
   out_44119932762400040[7] = 0;
   out_44119932762400040[8] = 0;
   out_44119932762400040[9] = 0;
   out_44119932762400040[10] = 1;
   out_44119932762400040[11] = 0;
   out_44119932762400040[12] = 0;
   out_44119932762400040[13] = 0;
   out_44119932762400040[14] = 0;
   out_44119932762400040[15] = 0;
   out_44119932762400040[16] = 0;
   out_44119932762400040[17] = 0;
   out_44119932762400040[18] = 0;
   out_44119932762400040[19] = 0;
   out_44119932762400040[20] = 1;
   out_44119932762400040[21] = 0;
   out_44119932762400040[22] = 0;
   out_44119932762400040[23] = 0;
   out_44119932762400040[24] = 0;
   out_44119932762400040[25] = 0;
   out_44119932762400040[26] = 0;
   out_44119932762400040[27] = 0;
   out_44119932762400040[28] = 0;
   out_44119932762400040[29] = 0;
   out_44119932762400040[30] = 1;
   out_44119932762400040[31] = 0;
   out_44119932762400040[32] = 0;
   out_44119932762400040[33] = 0;
   out_44119932762400040[34] = 0;
   out_44119932762400040[35] = 0;
   out_44119932762400040[36] = 0;
   out_44119932762400040[37] = 0;
   out_44119932762400040[38] = 0;
   out_44119932762400040[39] = 0;
   out_44119932762400040[40] = 1;
   out_44119932762400040[41] = 0;
   out_44119932762400040[42] = 0;
   out_44119932762400040[43] = 0;
   out_44119932762400040[44] = 0;
   out_44119932762400040[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_44119932762400040[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_44119932762400040[47] = -dt*stiffness_front*state[0]/state[1];
   out_44119932762400040[48] = -dt*stiffness_front*state[0]/state[1];
   out_44119932762400040[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_44119932762400040[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_44119932762400040[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_44119932762400040[52] = dt*stiffness_front*state[0]/state[1];
   out_44119932762400040[53] = -9.8100000000000005*dt;
   out_44119932762400040[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_44119932762400040[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_44119932762400040[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_44119932762400040[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_44119932762400040[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_44119932762400040[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_44119932762400040[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_44119932762400040[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_44119932762400040[62] = 0;
   out_44119932762400040[63] = 0;
   out_44119932762400040[64] = 0;
   out_44119932762400040[65] = 0;
   out_44119932762400040[66] = 0;
   out_44119932762400040[67] = 0;
   out_44119932762400040[68] = 0;
   out_44119932762400040[69] = 0;
   out_44119932762400040[70] = 1;
   out_44119932762400040[71] = 0;
   out_44119932762400040[72] = 0;
   out_44119932762400040[73] = 0;
   out_44119932762400040[74] = 0;
   out_44119932762400040[75] = 0;
   out_44119932762400040[76] = 0;
   out_44119932762400040[77] = 0;
   out_44119932762400040[78] = 0;
   out_44119932762400040[79] = 0;
   out_44119932762400040[80] = 1;
}
void h_25(double *state, double *unused, double *out_6485598065648488876) {
   out_6485598065648488876[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5094349825431601165) {
   out_5094349825431601165[0] = 0;
   out_5094349825431601165[1] = 0;
   out_5094349825431601165[2] = 0;
   out_5094349825431601165[3] = 0;
   out_5094349825431601165[4] = 0;
   out_5094349825431601165[5] = 0;
   out_5094349825431601165[6] = 1;
   out_5094349825431601165[7] = 0;
   out_5094349825431601165[8] = 0;
}
void h_24(double *state, double *unused, double *out_3840327759673094750) {
   out_3840327759673094750[0] = state[4];
   out_3840327759673094750[1] = state[5];
}
void H_24(double *state, double *unused, double *out_7320057609410469727) {
   out_7320057609410469727[0] = 0;
   out_7320057609410469727[1] = 0;
   out_7320057609410469727[2] = 0;
   out_7320057609410469727[3] = 0;
   out_7320057609410469727[4] = 1;
   out_7320057609410469727[5] = 0;
   out_7320057609410469727[6] = 0;
   out_7320057609410469727[7] = 0;
   out_7320057609410469727[8] = 0;
   out_7320057609410469727[9] = 0;
   out_7320057609410469727[10] = 0;
   out_7320057609410469727[11] = 0;
   out_7320057609410469727[12] = 0;
   out_7320057609410469727[13] = 0;
   out_7320057609410469727[14] = 1;
   out_7320057609410469727[15] = 0;
   out_7320057609410469727[16] = 0;
   out_7320057609410469727[17] = 0;
}
void h_30(double *state, double *unused, double *out_7466594280127437827) {
   out_7466594280127437827[0] = state[4];
}
void H_30(double *state, double *unused, double *out_6435703906786333696) {
   out_6435703906786333696[0] = 0;
   out_6435703906786333696[1] = 0;
   out_6435703906786333696[2] = 0;
   out_6435703906786333696[3] = 0;
   out_6435703906786333696[4] = 1;
   out_6435703906786333696[5] = 0;
   out_6435703906786333696[6] = 0;
   out_6435703906786333696[7] = 0;
   out_6435703906786333696[8] = 0;
}
void h_26(double *state, double *unused, double *out_5978476525921268144) {
   out_5978476525921268144[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1352846506557544941) {
   out_1352846506557544941[0] = 0;
   out_1352846506557544941[1] = 0;
   out_1352846506557544941[2] = 0;
   out_1352846506557544941[3] = 0;
   out_1352846506557544941[4] = 0;
   out_1352846506557544941[5] = 0;
   out_1352846506557544941[6] = 0;
   out_1352846506557544941[7] = 1;
   out_1352846506557544941[8] = 0;
}
void h_27(double *state, double *unused, double *out_3448812014204156191) {
   out_3448812014204156191[0] = state[3];
}
void H_27(double *state, double *unused, double *out_8610467218586758607) {
   out_8610467218586758607[0] = 0;
   out_8610467218586758607[1] = 0;
   out_8610467218586758607[2] = 0;
   out_8610467218586758607[3] = 1;
   out_8610467218586758607[4] = 0;
   out_8610467218586758607[5] = 0;
   out_8610467218586758607[6] = 0;
   out_8610467218586758607[7] = 0;
   out_8610467218586758607[8] = 0;
}
void h_29(double *state, double *unused, double *out_8410104133029100262) {
   out_8410104133029100262[0] = state[1];
}
void H_29(double *state, double *unused, double *out_5925472562471941512) {
   out_5925472562471941512[0] = 0;
   out_5925472562471941512[1] = 1;
   out_5925472562471941512[2] = 0;
   out_5925472562471941512[3] = 0;
   out_5925472562471941512[4] = 0;
   out_5925472562471941512[5] = 0;
   out_5925472562471941512[6] = 0;
   out_5925472562471941512[7] = 0;
   out_5925472562471941512[8] = 0;
}
void h_28(double *state, double *unused, double *out_4052127898880633708) {
   out_4052127898880633708[0] = state[0];
}
void H_28(double *state, double *unused, double *out_7438872494168079530) {
   out_7438872494168079530[0] = 1;
   out_7438872494168079530[1] = 0;
   out_7438872494168079530[2] = 0;
   out_7438872494168079530[3] = 0;
   out_7438872494168079530[4] = 0;
   out_7438872494168079530[5] = 0;
   out_7438872494168079530[6] = 0;
   out_7438872494168079530[7] = 0;
   out_7438872494168079530[8] = 0;
}
void h_31(double *state, double *unused, double *out_5190310781710711804) {
   out_5190310781710711804[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5124995787308561593) {
   out_5124995787308561593[0] = 0;
   out_5124995787308561593[1] = 0;
   out_5124995787308561593[2] = 0;
   out_5124995787308561593[3] = 0;
   out_5124995787308561593[4] = 0;
   out_5124995787308561593[5] = 0;
   out_5124995787308561593[6] = 0;
   out_5124995787308561593[7] = 0;
   out_5124995787308561593[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_5685699099789189329) {
  err_fun(nom_x, delta_x, out_5685699099789189329);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8297745826064505586) {
  inv_err_fun(nom_x, true_x, out_8297745826064505586);
}
void car_H_mod_fun(double *state, double *out_4159206022365713214) {
  H_mod_fun(state, out_4159206022365713214);
}
void car_f_fun(double *state, double dt, double *out_6336000373016609939) {
  f_fun(state,  dt, out_6336000373016609939);
}
void car_F_fun(double *state, double dt, double *out_44119932762400040) {
  F_fun(state,  dt, out_44119932762400040);
}
void car_h_25(double *state, double *unused, double *out_6485598065648488876) {
  h_25(state, unused, out_6485598065648488876);
}
void car_H_25(double *state, double *unused, double *out_5094349825431601165) {
  H_25(state, unused, out_5094349825431601165);
}
void car_h_24(double *state, double *unused, double *out_3840327759673094750) {
  h_24(state, unused, out_3840327759673094750);
}
void car_H_24(double *state, double *unused, double *out_7320057609410469727) {
  H_24(state, unused, out_7320057609410469727);
}
void car_h_30(double *state, double *unused, double *out_7466594280127437827) {
  h_30(state, unused, out_7466594280127437827);
}
void car_H_30(double *state, double *unused, double *out_6435703906786333696) {
  H_30(state, unused, out_6435703906786333696);
}
void car_h_26(double *state, double *unused, double *out_5978476525921268144) {
  h_26(state, unused, out_5978476525921268144);
}
void car_H_26(double *state, double *unused, double *out_1352846506557544941) {
  H_26(state, unused, out_1352846506557544941);
}
void car_h_27(double *state, double *unused, double *out_3448812014204156191) {
  h_27(state, unused, out_3448812014204156191);
}
void car_H_27(double *state, double *unused, double *out_8610467218586758607) {
  H_27(state, unused, out_8610467218586758607);
}
void car_h_29(double *state, double *unused, double *out_8410104133029100262) {
  h_29(state, unused, out_8410104133029100262);
}
void car_H_29(double *state, double *unused, double *out_5925472562471941512) {
  H_29(state, unused, out_5925472562471941512);
}
void car_h_28(double *state, double *unused, double *out_4052127898880633708) {
  h_28(state, unused, out_4052127898880633708);
}
void car_H_28(double *state, double *unused, double *out_7438872494168079530) {
  H_28(state, unused, out_7438872494168079530);
}
void car_h_31(double *state, double *unused, double *out_5190310781710711804) {
  h_31(state, unused, out_5190310781710711804);
}
void car_H_31(double *state, double *unused, double *out_5124995787308561593) {
  H_31(state, unused, out_5124995787308561593);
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
