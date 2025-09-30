/**************************************************************
***************************************************************
*** 
***   save.h
***
***   Jason Olejarz
***   2010-07-21
***
***   This is the header file for save.c.
***
***************************************************************
**************************************************************/

struct save_final_steps_data
{
	short int data_index_parameters;
	short int data_index_final_steps;
	int size;
};
struct save_final_steps_parameters
{
	int size;
	int index;
};

struct save_final_time_data
{
	short int data_index_parameters;
	short int data_index_final_time;
	int size;
};
struct save_final_time_parameters
{
	int size;
	int index;
};

short int save_final_steps(short int command, struct save_final_steps_data *command_data, void *data[], void *data_parameters[], short int data_size);
short int save_final_time(short int command, struct save_final_time_data *command_data, void *data[], void *data_parameters[], short int data_size);
