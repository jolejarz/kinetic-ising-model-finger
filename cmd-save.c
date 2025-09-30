/**************************************************************
***************************************************************
*** 
***   cmd-save.c
***
***   Jason Olejarz
***   2011-03-09
***
***   This file contains commands for setting up postprocessing.
***
***************************************************************
**************************************************************/

void cmd_fs()
{
	short int save_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_final_steps=arg_short_int[2];
	int num=arg_int[0];
	
	struct save_final_steps_data finalstepsdata;

	finalstepsdata.data_index_parameters=data_index_parameters;
	finalstepsdata.data_index_final_steps=data_index_final_steps;
	finalstepsdata.size=num;
	save_final_steps(command_insert, &finalstepsdata, data, data_parameters, data_num);

	list_insert(save, save_index, save_final_steps, save_num);
	
	return;
}

void cmd_ft()
{
	short int save_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_final_time=arg_short_int[2];
	int num=arg_int[0];
	
	struct save_final_time_data finaltimedata;

	finaltimedata.data_index_parameters=data_index_parameters;
	finaltimedata.data_index_final_time=data_index_final_time;
	finaltimedata.size=num;
	save_final_time(command_insert, &finaltimedata, data, data_parameters, data_num);

	list_insert(save, save_index, save_final_time, save_num);
	
	return;
}

