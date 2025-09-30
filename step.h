/**************************************************************
***************************************************************
*** 
***   step.h
***
***   Jason Olejarz
***   2011-01-27
***
***   This is the header file for step.c.
***
***************************************************************
**************************************************************/

struct step_average_height_3d_data
{
	short int data_index_parameters;
	short int data_index_trigger;
	double starting_time;
};
struct step_average_height_3d_parameters
{
	int size;
	int index;
};

struct step_average_height_4d_data
{
	short int data_index_parameters;
	short int data_index_trigger;
	double starting_time;
};
struct step_average_height_4d_parameters
{
	int size;
	int index;
};

struct step_check_greater_than_zero_data
{
	short int data_index_parameters;
};
struct step_check_greater_than_zero_parameters
{
	int size;
	int index;
};

struct step_check_greater_than_2L_data
{
	short int data_index_parameters;
};
struct step_check_greater_than_2L_parameters
{
	int size;
	int index;
};

struct step_flips_data
{
	short int data_index_parameters;
	short int data_index_flips;
};
struct step_flips_parameters
{
	int size;
	int index;
};

struct step_time_data
{
	short int data_index_parameters;
	short int data_index_trigger;
	short int data_index_time;
};
struct step_time_parameters
{
	int size;
	int index;
};

struct step_trigger_steps_data
{
	short int data_index_parameters;
	short int data_index_trigger;
	unsigned long int steps_interval;
	short int progress;
};
struct step_trigger_time_data
{
	short int data_index_parameters;
	short int data_index_trigger;
	double time_interval;
	short int progress;
};
struct step_trigger_time_once_data
{
	short int data_index_parameters;
	short int data_index_trigger;
	double time;
	int runs;
};
// The parameters data index for a trigger is the same whether the trigger is after a number of steps
// have elapsed or after an amount of time has elapsed.
struct step_trigger_parameters
{
	int total;
	int current;
	unsigned long int steps;
	double time;
};

struct step_velocity_data
{
	short int data_index_parameters;
	short int data_index_trigger;
	short int data_index_velocity;
};
struct step_velocity_parameters
{
	int size;
	int index;
};

struct step_volume_data
{
	short int data_index_parameters;
	short int data_index_trigger;
	short int data_index_volume;
};
struct step_volume_parameters
{
	int size;
	int index;
};

short int step_average_height_3d(short int command, struct step_average_height_3d_data *command_data, void *data[], void *data_parameters[], short int data_size);
short int step_average_height_4d(short int command, struct step_average_height_4d_data *command_data, void *data[], void *data_parameters[], short int data_size);
short int step_check_greater_than_zero(short int command, struct step_check_greater_than_zero_data *command_data, void *data[], void *data_parameters[], short int data_size);
short int step_check_greater_than_2L(short int command, struct step_check_greater_than_2L_data *command_data, void *data[], void *data_parameters[], short int data_size);
short int step_flips(short int command, struct step_flips_data *command_data, void *data[], void *data_parameters[], short int data_size);
short int step_time(short int command, struct step_time_data *command_data, void *data[], void *data_parameters[], short int data_size);
short int step_trigger_steps(short int command, struct step_trigger_steps_data *command_data, void *data[], void *data_parameters[], short int data_size);
short int step_trigger_time(short int command, struct step_trigger_time_data *command_data, void *data[], void *data_parameters[], short int data_size);
short int step_velocity_2d(short int command, struct step_velocity_data *command_data, void *data[], void *data_parameters[], short int data_size);
short int step_velocity(short int command, struct step_velocity_data *command_data, void *data[], void *data_parameters[], short int data_size);
short int step_velocity_4d(short int command, struct step_velocity_data *command_data, void *data[], void *data_parameters[], short int data_size);
short int step_volume(short int command, struct step_volume_data *command_data, void *data[], void *data_parameters[], short int data_size);

