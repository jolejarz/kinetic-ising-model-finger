/**************************************************************
***************************************************************
*** 
***   save.c
***
***   Jason Olejarz
***   2010-07-21
***
***   This file contains the routines used by 'calc' to save data after each run of 'evolve'.
***
***************************************************************
**************************************************************/

#include "includes.h"

short int save_final_steps(short int command, struct save_final_steps_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct save_final_steps_data cmd_data;
	
	static double *final_steps;

	static struct run2d_parameters *parameters;
	static int *parameters_size;
	
	static struct save_final_steps_parameters *final_steps_parameters;

	switch (command)
	{
		case command_info: {printf("save_final_steps\n"); return result_continue;}
		case command_insert:
		{
			memcpy(&cmd_data, command_data, sizeof(struct save_final_steps_data));

			return result_continue;
		}
		case command_begin:
		{
			if (data_input(data, data_parameters, &parameters, &parameters_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &final_steps, &final_steps_parameters, cmd_data.size*sizeof(double), sizeof(struct save_final_steps_parameters), cmd_data.data_index_final_steps, data_size)==1) return result_error;
			
			final_steps_parameters->index=0;
			final_steps_parameters->size=0;
			
			return result_continue;
		}
		case command_run:
		{
			*(final_steps+(final_steps_parameters->index))=(double)(parameters->steps);
			
			(final_steps_parameters->index)++;
			final_steps_parameters->size+=sizeof(double);

			return result_continue;
		}
		default: return result_continue;
	}
}

short int save_final_time(short int command, struct save_final_time_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct save_final_time_data cmd_data;
	
	static double *final_time;

	static struct run2d_parameters *parameters;
	static int *parameters_size;
	
	static struct save_final_time_parameters *final_time_parameters;

	switch (command)
	{
		case command_info: {printf("save_final_time\n"); return result_continue;}
		case command_insert:
		{
			memcpy(&cmd_data, command_data, sizeof(struct save_final_time_data));

			return result_continue;
		}
		case command_begin:
		{
			if (data_input(data, data_parameters, &parameters, &parameters_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &final_time, &final_time_parameters, cmd_data.size*sizeof(double), sizeof(struct save_final_time_parameters), cmd_data.data_index_final_time, data_size)==1) return result_error;
			
			final_time_parameters->index=0;
			final_time_parameters->size=0;
			
			return result_continue;
		}
		case command_run:
		{
			*(final_time+(final_time_parameters->index))=parameters->time;
			
			(final_time_parameters->index)++;
			final_time_parameters->size+=sizeof(double);

			return result_continue;
		}
		default: return result_continue;
	}
}
