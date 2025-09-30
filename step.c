/**************************************************************
***************************************************************
*** 
***   step.c
***
***   Jason Olejarz
***   2011-01-27
***
***   This file contains the routines used by 'evolve' for intermediate processing.
***
***************************************************************
**************************************************************/

#include "includes.h"

short int step_average_height_3d(short int command, struct step_average_height_3d_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_average_height_3d_data cmd_data;
	
	static struct run_parameters *p;
	static int *p_size;
	static short int *trigger;
	static struct step_trigger_parameters *trigger_parameters;
	
	static int i, xylen, min_height, num_saves;
	
	switch (command)
	{
		case command_info: {printf("step_average_height_3d\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_average_height_3d_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_input(data, data_parameters, &trigger, &trigger_parameters, cmd_data.data_index_trigger, data_size)==1) return result_error;
			
			xylen=(p->xlen)*(p->ylen);
			
			num_saves=0;
			
			memset (p->average_height, 0, sizeof(double)*xylen);
			
			return result_continue;
		}
		case command_run:
		{
			if (*trigger==1 && (p->time)>cmd_data.starting_time)
			{
				// Determine the minimum value for the height.
				min_height=*(p->height);
				for (i=1; i<xylen; i++)
				{
					if (*(p->height+i)<min_height) min_height=*(p->height+i);
				}

				// Update the averages.
				for (i=0; i<xylen; i++)
				{
					*(p->average_height+i)+=(double)(*(p->height+i)-min_height);
				}
				
				num_saves++;
			}

			return result_continue;
		}
		case command_end:
		{
			// After the simulation is finished, get the average.
			for (i=0; i<xylen; i++)
			{
				*(p->average_height+i)/=(double)num_saves;
			}
			
			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_average_height_4d(short int command, struct step_average_height_4d_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_average_height_4d_data cmd_data;
	
	static struct run_parameters_4d *p;
	static int *p_size;
	static short int *trigger;
	static struct step_trigger_parameters *trigger_parameters;
	
	static int i, xyqlen, min_height, num_saves;
	
	switch (command)
	{
		case command_info: {printf("step_average_height_4d\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_average_height_4d_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_input(data, data_parameters, &trigger, &trigger_parameters, cmd_data.data_index_trigger, data_size)==1) return result_error;
			
			xyqlen=(p->xlen)*(p->ylen)*(p->qlen);
			
			num_saves=0;
			
			memset (p->average_height, 0, sizeof(double)*xyqlen);
			
			return result_continue;
		}
		case command_run:
		{
			if (*trigger==1 && (p->time)>cmd_data.starting_time)
			{
				// Determine the minimum value for the height.
				min_height=*(p->height);
				for (i=1; i<xyqlen; i++)
				{
					if (*(p->height+i)<min_height) min_height=*(p->height+i);
				}

				// Update the averages.
				for (i=0; i<xyqlen; i++)
				{
					*(p->average_height+i)+=(double)(*(p->height+i)-min_height);
				}
				
				num_saves++;
			}

			return result_continue;
		}
		case command_end:
		{
			// After the simulation is finished, get the average.
			for (i=0; i<xyqlen; i++)
			{
				*(p->average_height+i)/=(double)num_saves;
			}
			
			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_check_greater_than_zero(short int command, struct step_check_greater_than_zero_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_check_greater_than_zero_data cmd_data;
	
	static struct run2d_parameters *p;
	static int *p_size;
	
	static int num_greater_than_zero;
	
	switch (command)
	{
		case command_info: {printf("step_check_greater_than_zero\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_check_greater_than_zero_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			
			return result_continue;
		}
		case command_begin:
		{
			num_greater_than_zero=0;
			
			return result_continue;
		}
		case command_run:
		{
			if (p->move==2 && *(p->height+(p->coordinate))==1) num_greater_than_zero++;
			else if (p->move==1 && *(p->height+(p->coordinate))==0) num_greater_than_zero--;

			if (num_greater_than_zero==p->xlen) return result_done;

			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_check_greater_than_2L(short int command, struct step_check_greater_than_2L_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_check_greater_than_2L_data cmd_data;
	
	static struct run2d_parameters *p;
	static int *p_size;
	
	static int num_greater_than_2L;
	
	switch (command)
	{
		case command_info: {printf("step_check_greater_than_2L\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_check_greater_than_2L_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			
			return result_continue;
		}
		case command_begin:
		{
			num_greater_than_2L=0;
			
			return result_continue;
		}
		case command_run:
		{
			if (p->move==2 && *(p->height+(p->coordinate))==(p->xlen)+1) num_greater_than_2L++;
			else if (p->move==1 && *(p->height+(p->coordinate))==p->xlen) num_greater_than_2L--;

			if (num_greater_than_2L==p->xlen) return result_done;

			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_flips(short int command, struct step_flips_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_flips_data cmd_data;
	
	static struct run_parameters *p;
	static int *p_size;
	static int *flips;
	static struct step_flips_parameters *flips_parameters;
	
	switch (command)
	{
		case command_info: {printf("step_flips\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_flips_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &flips, &flips_parameters, (int)(sizeof(int)*2*(p->maxsteps)), sizeof(struct step_flips_parameters), cmd_data.data_index_flips, data_size)==1) return result_error;

			flips_parameters->size=0;
			flips_parameters->index=0;

			return result_continue;
		}
		case command_run:
		{
			*(flips+(flips_parameters->index)++)=p->coordinate;
			*(flips+(flips_parameters->index)++)=p->move;

			flips_parameters->size+=2*sizeof(int);

			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_time(short int command, struct step_time_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_time_data cmd_data;
	
	static struct run_parameters *p;
	static int *p_size;
	static short int *trigger;
	static struct step_trigger_parameters *trigger_parameters;
	static double *time;
	static struct step_time_parameters *time_parameters;
	
	switch (command)
	{
		case command_info: {printf("step_time\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_time_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_input(data, data_parameters, &trigger, &trigger_parameters, cmd_data.data_index_trigger, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &time, &time_parameters, sizeof(double)*(trigger_parameters->total), sizeof(struct step_time_parameters), cmd_data.data_index_time, data_size)==1) return result_error;
			
			time_parameters->size=0;
			time_parameters->index=0;

			return result_continue;
		}
		case command_run:
		{
			if (*trigger==1)
			{
				*(time+(time_parameters->index))=p->time;
				
				(time_parameters->size)+=sizeof(double);
				(time_parameters->index)++;
			}

			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_trigger_steps(short int command, struct step_trigger_steps_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_trigger_steps_data cmd_data;
	
	static struct run2d_parameters *p;
	static int *p_size;
	static short int *trigger;
	static struct step_trigger_parameters *trigger_parameters;
	
	switch (command)
	{
		case command_begin:
		{
			if (cmd_data.progress==1)
			{
				printf("Processing...      ");
				fflush(stdout);
			}
			return result_continue;
		}
		case command_end:
		{
			if (cmd_data.progress==1)
			{
				printf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\bDone                    \n");
				fflush(stdout);
			}
			return result_continue;
		}
		case command_info: {printf("step_trigger_steps\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_trigger_steps_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &trigger, &trigger_parameters, sizeof(short int), sizeof(struct step_trigger_parameters), cmd_data.data_index_trigger, data_size)==1) return result_error;
			
			trigger_parameters->total=((p->maxsteps)-(p->steps))/cmd_data.steps_interval;
			trigger_parameters->current=0;
			trigger_parameters->steps=p->steps;
			
			return result_continue;
		}
		case command_run:
		{
			if ((p->steps)%cmd_data.steps_interval==0)
			{
				*trigger=1;
				(trigger_parameters->current)++;
				trigger_parameters->steps=p->steps;

				if (cmd_data.progress==1)
				{
					printf("\b\b\b\b\b");
					printf("%4.1lf%%", 100*(trigger_parameters->current)/(double)(trigger_parameters->total));
					fflush(stdout);
				}
			}
			else *trigger=0;

			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_trigger_time(short int command, struct step_trigger_time_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_trigger_time_data cmd_data;
	
	static struct run2d_parameters *p;
	static int *p_size;
	static short int *trigger;
	static struct step_trigger_parameters *trigger_parameters;
	
	static double time_elapsed;
	
	switch (command)
	{
		case command_begin:
		{
			if (cmd_data.progress==1)
			{
				printf("Processing...      ");
				fflush(stdout);
			}
			return result_continue;
		}
		case command_end:
		{
			if (cmd_data.progress==1)
			{
				printf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\bDone                    \n");
				fflush(stdout);
			}
			return result_continue;
		}
		case command_info: {printf("step_trigger_time\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_trigger_time_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &trigger, &trigger_parameters, sizeof(short int), sizeof(struct step_trigger_parameters), cmd_data.data_index_trigger, data_size)==1) return result_error;
			
			trigger_parameters->total=(int)(((p->maxtime)-(p->time))/cmd_data.time_interval);
			trigger_parameters->current=0;
			trigger_parameters->time=p->time;
			
			time_elapsed=p->time;
			
			return result_continue;
		}
		case command_run:
		{
			if (p->time-time_elapsed>cmd_data.time_interval)
			{
				*trigger=1;
				(trigger_parameters->current)++;
				time_elapsed+=cmd_data.time_interval;
				trigger_parameters->time=time_elapsed;

				if (cmd_data.progress==1)
				{
					printf("\b\b\b\b\b");
					printf("%4.1lf%%", 100*(trigger_parameters->current)/(double)(trigger_parameters->total));
					fflush(stdout);
				}
			}
			else *trigger=0;

			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_velocity_2d(short int command, struct step_velocity_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_velocity_data cmd_data;
	
	static struct run_parameters *p;
	static int *p_size;
	static short int *trigger;
	static struct step_trigger_parameters *trigger_parameters;
	static double *velocity;
	static struct step_velocity_parameters *velocity_parameters;
	
	static long int distance;
	static double time_elapsed;
	
	switch (command)
	{
		case command_info: {printf("step_velocity_2d\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_velocity_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_input(data, data_parameters, &trigger, &trigger_parameters, cmd_data.data_index_trigger, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &velocity, &velocity_parameters, sizeof(double)*(trigger_parameters->total), sizeof(struct step_velocity_parameters), cmd_data.data_index_velocity, data_size)==1) return result_error;
			
			velocity_parameters->size=0;
			velocity_parameters->index=0;

			distance=0;
			time_elapsed=0;
			
			return result_continue;
		}
		case command_run:
		{
			if (p->move==2) distance++; else if (p->move==1) distance--;
			
			if (*trigger==1)
			{
				*(velocity+(velocity_parameters->index))=distance/(double)(p->xlen)/((p->time)-time_elapsed);

				distance=0;
				time_elapsed=p->time;
				
				(velocity_parameters->size)+=sizeof(double);
				(velocity_parameters->index)++;
			}

			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_velocity(short int command, struct step_velocity_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_velocity_data cmd_data;
	
	static struct run_parameters *p;
	static int *p_size;
	static short int *trigger;
	static struct step_trigger_parameters *trigger_parameters;
	static double *velocity;
	static struct step_velocity_parameters *velocity_parameters;
	
	static long int distance;
	static double time_elapsed;
	
	switch (command)
	{
		case command_info: {printf("step_velocity\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_velocity_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_input(data, data_parameters, &trigger, &trigger_parameters, cmd_data.data_index_trigger, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &velocity, &velocity_parameters, sizeof(double)*(trigger_parameters->total), sizeof(struct step_velocity_parameters), cmd_data.data_index_velocity, data_size)==1) return result_error;
			
			velocity_parameters->size=0;
			velocity_parameters->index=0;

			distance=0;
			time_elapsed=0;
			
			return result_continue;
		}
		case command_run:
		{
			if (p->move==2) distance++; else if (p->move==1) distance--;
			
			if (*trigger==1)
			{
				*(velocity+(velocity_parameters->index))=distance/(double)((p->xlen)*(p->ylen))/((p->time)-time_elapsed);
				
				distance=0;
				time_elapsed=p->time;
				
				(velocity_parameters->size)+=sizeof(double);
				(velocity_parameters->index)++;
			}

			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_velocity_4d(short int command, struct step_velocity_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_velocity_data cmd_data;
	
	static struct run_parameters_4d *p;
	static int *p_size;
	static short int *trigger;
	static struct step_trigger_parameters *trigger_parameters;
	static double *velocity;
	static struct step_velocity_parameters *velocity_parameters;
	
	static long int distance;
	static double time_elapsed;
	
	switch (command)
	{
		case command_info: {printf("step_velocity_4d\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_velocity_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_input(data, data_parameters, &trigger, &trigger_parameters, cmd_data.data_index_trigger, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &velocity, &velocity_parameters, sizeof(double)*(trigger_parameters->total), sizeof(struct step_velocity_parameters), cmd_data.data_index_velocity, data_size)==1) return result_error;
			
			velocity_parameters->size=0;
			velocity_parameters->index=0;

			distance=0;
			time_elapsed=0;
			
			return result_continue;
		}
		case command_run:
		{
			if (p->move==2) distance++; else if (p->move==1) distance--;
			
			if (*trigger==1)
			{
				*(velocity+(velocity_parameters->index))=distance/(double)((p->xlen)*(p->ylen)*(p->qlen))/((p->time)-time_elapsed);
				
				distance=0;
				time_elapsed=p->time;
				
				(velocity_parameters->size)+=sizeof(double);
				(velocity_parameters->index)++;
			}

			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_volume(short int command, struct step_volume_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_volume_data cmd_data;
	
	static struct run_parameters *p;
	static int *p_size;
	static short int *trigger;
	static struct step_trigger_parameters *trigger_parameters;
	static double *volume;
	static struct step_volume_parameters *volume_parameters;
	
	static long int volume_value;
	
	switch (command)
	{
		case command_info: {printf("step_volume\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_volume_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_input(data, data_parameters, &trigger, &trigger_parameters, cmd_data.data_index_trigger, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &volume, &volume_parameters, sizeof(double)*(trigger_parameters->total), sizeof(struct step_volume_parameters), cmd_data.data_index_volume, data_size)==1) return result_error;
			
			volume_parameters->size=0;
			volume_parameters->index=0;

			return result_continue;
		}
		case command_begin:
		{
			volume_value=0;

			return result_continue;
		}
		case command_run:
		{
			if (p->move==2) volume_value++;
			else if (p->move==1) volume_value--;

			if (*trigger==1)
			{
				*(volume+(volume_parameters->index))=(double)(volume_value);
				
				(volume_parameters->size)+=sizeof(double);
				(volume_parameters->index)++;
			}

			return result_continue;
		}
		default: return result_continue;
	}
}

