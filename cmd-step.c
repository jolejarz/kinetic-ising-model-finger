/**************************************************************
***************************************************************
*** 
***   cmd-step.c
***
***   Jason Olejarz
***   2011-01-27
***
***   This file contains commands for intermediate processing.
***
***************************************************************
**************************************************************/

void cmd_avgh3d()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_trigger=arg_short_int[2];
	double starting_time=arg_double[0];
	
	struct step_average_height_3d_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_trigger=data_index_trigger;
	command_data.starting_time=starting_time;
	
	step_average_height_3d(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_average_height_3d, step_num);
	
	return;
}

void cmd_avgh4d()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_trigger=arg_short_int[2];
	double starting_time=arg_double[0];
	
	struct step_average_height_4d_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_trigger=data_index_trigger;
	command_data.starting_time=starting_time;
	
	step_average_height_4d(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_average_height_4d, step_num);
	
	return;
}

void cmd_checkgt0()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	
	struct step_check_greater_than_zero_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	
	step_check_greater_than_zero(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_check_greater_than_zero, step_num);
	
	return;
}

void cmd_checkgt2L()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	
	struct step_check_greater_than_2L_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	
	step_check_greater_than_2L(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_check_greater_than_2L, step_num);
	
	return;
}

void cmd_flips()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_flips=arg_short_int[2];
	
	struct step_flips_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_flips=data_index_flips;

	step_flips(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_flips, step_num);
	
	return;
}

void cmd_time()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_trigger=arg_short_int[2];
	short int data_index_time=arg_short_int[3];
	
	struct step_time_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_trigger=data_index_trigger;
	command_data.data_index_time=data_index_time;
	
	step_time(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_time, step_num);
	
	return;
}

void cmd_trigs()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_trigger=arg_short_int[2];
	unsigned long int steps_interval=arg_unsigned_long_int[0];
	short int progress=arg_short_int[3];
	
	struct step_trigger_steps_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_trigger=data_index_trigger;
	command_data.steps_interval=steps_interval;
	command_data.progress=progress;

	step_trigger_steps(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_trigger_steps, step_num);
	
	return;
}

void cmd_trigt()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_trigger=arg_short_int[2];
	double time_interval=arg_double[0];
	short int progress=arg_short_int[3];
	
	struct step_trigger_time_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_trigger=data_index_trigger;
	command_data.time_interval=time_interval;
	command_data.progress=progress;

	step_trigger_time(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_trigger_time, step_num);
	
	return;
}

void cmd_vel2d()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_trigger=arg_short_int[2];
	short int data_index_velocity=arg_short_int[3];
	
	struct step_velocity_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_velocity=data_index_velocity;
	command_data.data_index_trigger=data_index_trigger;

	step_velocity_2d(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_velocity_2d, step_num);
	
	return;
}

void cmd_vel()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_trigger=arg_short_int[2];
	short int data_index_velocity=arg_short_int[3];
	
	struct step_velocity_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_velocity=data_index_velocity;
	command_data.data_index_trigger=data_index_trigger;

	step_velocity(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_velocity, step_num);
	
	return;
}

void cmd_vel4d()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_trigger=arg_short_int[2];
	short int data_index_velocity=arg_short_int[3];
	
	struct step_velocity_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_velocity=data_index_velocity;
	command_data.data_index_trigger=data_index_trigger;

	step_velocity_4d(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_velocity_4d, step_num);
	
	return;
}

void cmd_volume()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_trigger=arg_short_int[2];
	short int data_index_volume=arg_short_int[3];
	
	struct step_volume_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_trigger=data_index_trigger;
	command_data.data_index_volume=data_index_volume;

	step_volume(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_volume, step_num);
	
	return;
}

