/**************************************************************
***************************************************************
*** 
***   run.h
***
***   Jason Olejarz
***   2011-01-26
***
***   This is the header file for run.c.
***
***************************************************************
**************************************************************/

// `increment_corners' is set to zero for the finger.
// It is set greater than zero if a plane with constant velocity is being evolved.
//   `1' means the constant velocity plane is being evolved, but the four corner
//   heights are currently frozen.
//   A value greater than `1' is set by `step_constant_velocity' when it is
//   triggered to increment the four heights.

struct run2d_parameters
{
	struct rng_struct *rng_struct;
	unsigned long int maxsteps;
	double maxtime;
	int *map_out;
	int *index_out;
	int *map_in;
	int *index_in;
	int coordinate;
	short int move;
	unsigned long int steps;
	double time;
	int xlen;
	int *height;
	int *state_out;		// This is used only for run2d, not run2dnnn.
	int *state_in;		// This is used only for run2d, not run2dnnn.
	// The following fields are used only for diagonal ferromagnetic interactions.
	double rate_factor;
	double time_factor;
	int *state_minus;
	int *state_plus;
	int *map_out_2;
	int *index_out_2;
	int *map_in_2;
	int *index_in_2;
};

struct run_parameters
{
	struct rng_struct *rng_struct;
	unsigned long int maxsteps;
	double maxtime;
	int *map_out;
	int *index_out;
	int *map_in;
	int *index_in;
	int coordinate;
	short int move;
	unsigned long int steps;
	double time;
	int *height;
	int xlen;
	int ylen;
	int *height_initial;
	int *statex_out_initial;
	int *statex_out;
	int *statex_in_initial;
	int *statex_in;
	int *statey_out_initial;
	int *statey_out;
	int *statey_in_initial;
	int *statey_in;
	double *average_height;
};

/*
struct run2dnnn_parameters
{
	struct rng_struct *rng_struct;
	unsigned long int maxsteps;
	double maxtime;
	int *map_out;
	int *index_out;
	int *map_in;
	int *index_in;
	int coordinate;
	short int move;
	unsigned long int steps;
	double time;
	int *height;
	int xlen;
	int *state_minus;
	int *state_plus;
	double rate_factor;
	double time_factor;
	int *map_out_2;
	int *index_out_2;
	int *map_in_2;
	int *index_in_2;
};
*/

struct run_parameters_4d
{
	struct rng_struct *rng_struct;
	unsigned long int maxsteps;
	double maxtime;
	int *map_out;
	int *index_out;
	int *map_in;
	int *index_in;
	int coordinate;
	short int move;
	unsigned long int steps;
	double time;
	int xlen;
	int ylen;
	int qlen;
	int *height_initial;
	int *height;
	int *statex_out_initial;
	int *statex_out;
	int *statex_in_initial;
	int *statex_in;
	int *statey_out_initial;
	int *statey_out;
	int *statey_in_initial;
	int *statey_in;
	int *stateq_out_initial;
	int *stateq_out;
	int *stateq_in_initial;
	int *stateq_in;
	double *average_height;
};

short int run2d (short int (*step[])(), short int step_size, void *data[], void *data_parameters[], short int data_size, struct run2d_parameters *parameters);
short int run2dnnn (short int (*step[])(), short int step_size, void *data[], void *data_parameters[], short int data_size, struct run2d_parameters *parameters);
short int run3d (short int (*step[])(), short int step_size, void *data[], void *data_parameters[], short int data_size, struct run_parameters *parameters);
short int run4d (short int (*step[])(), short int step_size, void *data[], void *data_parameters[], short int data_size, struct run_parameters_4d *parameters);
