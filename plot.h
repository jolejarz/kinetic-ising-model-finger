/**************************************************************
***************************************************************
*** 
***   plot.h
***
***   Jason Olejarz
***   2011-01-27
***
***   This is the header file for plot.c.
***
***************************************************************
**************************************************************/

void animate_3d(struct run_parameters *parameters, int *flips, double edge_alpha, int steps_interval, double time_delay, int max_height, short int save_frames, char data_filename[], FILE *data, FILE *plot);
void animate_3d_real_time(struct run_parameters *parameters, int *flips, double edge_alpha, double *time, int beginning_step, int steps, double beginning_time, double ending_time, double time_interval, double time_delay, int max_height, short int save_frames, char data_filename[], FILE *data, FILE *plot);
void plot_2d(struct run_parameters *parameters, FILE *data);
void plot_3d(struct run_parameters *parameters, double edge_alpha, int max_height, char data_filename[], FILE *data, FILE *plot);
void plot_diag_3d(struct run_parameters *parameters, FILE *data, short int average);
void plot_diag_4d_x(struct run_parameters_4d *parameters, FILE *data, short int average);
void plot_plane_3d_a(struct run_parameters *parameters, FILE *data, short int average, int x_value, int y_value);
void plot_plane_3d_b(struct run_parameters *parameters, FILE *data, short int average, int x_value, int y_value);
void plot_plane_3d_x(struct run_parameters *parameters, FILE *data, short int average, int y_value);
void plot_plane_3d_y(struct run_parameters *parameters, FILE *data, short int average, int y_value);
void plot_plane_4d_x(struct run_parameters_4d *parameters, FILE *data, short int average, int y_value, int q_value);
void plot_plane_4d_y(struct run_parameters_4d *parameters, FILE *data, short int average, int x_value, int q_value);
void plot_plane_4d_q(struct run_parameters_4d *parameters, FILE *data, short int average, int x_value, int y_value);

