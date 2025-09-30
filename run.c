/**************************************************************
***************************************************************
*** 
***   run.c
***
***   Jason Olejarz
***   2011-01-25
***
***   This file contains the core calculations for evolving the interfaces.
***
***************************************************************
**************************************************************/

#include "includes.h"

short int run2d (short int (*step[])(), short int step_size, void *data[], void *data_parameters[], short int data_size, struct run2d_parameters *parameters)
{
	// Load all parameter values.
	struct rng_struct *rng_struct=parameters->rng_struct;
	int xlen=parameters->xlen;
	int *map_out=parameters->map_out;
	int *index_out=parameters->index_out;
	int *map_in=parameters->map_in;
	int *index_in=parameters->index_in;
	int *height=parameters->height;
	int *state_out=parameters->state_out;
	int *state_in=parameters->state_in;

	short int result, step_index=0, evolve_continue=1;
	
	// Contains the largest number that can be produced by the RNG plus 1.
	long double largest_random_number_plus_1;
	
	// The largest random number that can be generated plus 1 is 2^64.
	largest_random_number_plus_1=(long double)pow(2,16);
	largest_random_number_plus_1*=(long double)pow(2,16);
	largest_random_number_plus_1*=(long double)pow(2,16);
	largest_random_number_plus_1*=(long double)pow(2,16);

	// A random number between 0 inclusive and 1 exclusive is stored here.
	long double random_number;
	
	int a, b, i, j;

	int x;

	int xminus;
	int xplus;

	int area=xlen;

	int holes_out[3]={};
	int holes_out_count=0;
	int holes_in[3]={};
	int holes_in_count=0;
	
	// Send 'begin' to all functions in 'step'.
	if (step!=0)
	{
		while (step[step_index]!=0 && step_index<step_size)
		{
			if (step[step_index++](command_begin, 0, data, data_parameters, data_size, parameters)==result_error) return result_error;
		}
		step_index=0;
	}

	parameters->coordinate=0;
	parameters->move=0;
	
	// If both 'maxsteps' and 'maxtime' are zero, then there is nothing to do.
	if (parameters->maxsteps==0 && parameters->maxtime==0) return 0;
	
	// If the numbers of outer and inner corners are both zero, then there is nothing to do.
	if (*index_out==0 && *index_in==0) return 0;

	do
	{
		// Increment the number of steps.
		(parameters->steps)++;

		// Update the time elapsed.  The time increment is drawn from an
		// exponential distribution.
		rng_struct->rng_next(rng_struct);
		random_number=(rng_struct->current_double);
		(parameters->time)+=(double)(-log(1-random_number)/(*index_out+*index_in));
		
		// This random number is used to determine whether the flipped spin is an outer or inner corner.
		rng_struct->rng_next(rng_struct);
		random_number=(rng_struct->current_double);

		if (random_number<*index_out/(long double)(*index_out+*index_in))
		{
			rng_struct->rng_next(rng_struct);
			random_number=(rng_struct->current_double);

			j=1+(int)((*index_out)*random_number);
			
			x=*(index_out+j);

			// Determine the coordinates of the neighboring spins, accounting for the boundary conditions.
			if (x==0) xminus=xlen-1;
			else xminus=x-1;
			if (x==xlen-1) xplus=0;
			else xplus=x+1;

			// Update the state arrays.
			if (x>0 && *(height+x)==*(height+xminus))
			{
				(*(state_in+x))++;
				(*(state_out+xminus))++;
			}
			else if (x>0 && *(height+x)==*(height+xminus)-1)
			{
				(*(state_out+x))--;
				(*(state_in+xminus))--;
			}
			if (x<xlen-1 && *(height+x)==*(height+xplus))
			{
				(*(state_in+x))++;
				(*(state_out+xplus))++;
			}
			else if (x<xlen-1 && *(height+x)==*(height+xplus)-1)
			{
				(*(state_out+x))--;
				(*(state_in+xplus))--;
			}

			// Increase the selected height.
			(*(height+x))++;

			// Save info on the spin that flipped.
			parameters->coordinate=x;
			parameters->move=2;

			// If the flipped spin became active, enable it.
			if (*(map_in+x)==0 && *(state_in+x)>0)
			{
				(*index_in)++;
				*(index_in+*index_in)=x;
				*(map_in+x)=*index_in;
			}
			// If the flipped spin became inactive, disable it.
			if (*(map_out+x)!=0 && *(state_out+x)==0)
			{
				*(index_out+j)=0;
				holes_out[holes_out_count++]=j;
				*(map_out+x)=0;
			}

			// If any of the neighboring spins became active, enable them.
			if (x>0 && *(map_out+xminus)==0 && *(state_out+xminus)>0)
			{
				(*index_out)++;
				*(index_out+*index_out)=xminus;
				*(map_out+xminus)=*index_out;
			}
			if (x<xlen-1 && *(map_out+xplus)==0 && *(state_out+xplus)>0)
			{
				(*index_out)++;
				*(index_out+*index_out)=xplus;
				*(map_out+xplus)=*index_out;
			}

			// If any of the neighboring spins became inactive, disable them.
			if (x>0 && *(map_in+xminus)!=0 && *(state_in+xminus)==0)
			{
				*(index_in+*(map_in+xminus))=0;
				holes_in[holes_in_count++]=*(map_in+xminus);
				*(map_in+xminus)=0;
			}
			if (x<xlen-1 && *(map_in+xplus)!=0 && *(state_in+xplus)==0)
			{
				*(index_in+*(map_in+xplus))=0;
				holes_in[holes_in_count++]=*(map_in+xplus);
				*(map_in+xplus)=0;
			}
		}
		else
		{
			rng_struct->rng_next(rng_struct);
			random_number=(rng_struct->current_double);

			j=1+(int)((*index_in)*random_number);
			
			x=*(index_in+j);

			// Determine the coordinates of the neighboring spins, accounting for the boundary conditions.
			if (x==0) xminus=xlen-1;
			else xminus=x-1;
			if (x==xlen-1) xplus=0;
			else xplus=x+1;

			// Update the state arrays.
			if (x>0 && *(height+x)==*(height+xminus))
			{
				(*(state_out+x))++;
				(*(state_in+xminus))++;
			}
			else if (x>0 && *(height+x)==*(height+xminus)+1)
			{
				(*(state_in+x))--;
				(*(state_out+xminus))--;
			}
			if (x<xlen-1 && *(height+x)==*(height+xplus))
			{
				(*(state_out+x))++;
				(*(state_in+xplus))++;
			}
			else if (x<xlen-1 && *(height+x)==*(height+xplus)+1)
			{
				(*(state_in+x))--;
				(*(state_out+xplus))--;
			}

			// Decrease the selected height.
			(*(height+x))--;

			// Save info on the spin that flipped.
			parameters->coordinate=x;
			parameters->move=1;

			// If the flipped spin became active, enable it.
			if (*(map_out+x)==0 && *(state_out+x)>0)
			{
				(*index_out)++;
				*(index_out+*index_out)=x;
				*(map_out+x)=*index_out;
			}
			// If the flipped spin became inactive, disable it.
			if (*(map_in+x)!=0 && *(state_in+x)==0)
			{
				*(index_in+j)=0;
				holes_in[holes_in_count++]=j;
				*(map_in+x)=0;
			}

			// If any of the neighboring spins became active, enable them.
			if (x>0 && *(map_in+xminus)==0 && *(state_in+xminus)>0)
			{
				(*index_in)++;
				*(index_in+*index_in)=xminus;
				*(map_in+xminus)=*index_in;
			}
			if (x<xlen-1 && *(map_in+xplus)==0 && *(state_in+xplus)>0)
			{
				(*index_in)++;
				*(index_in+*index_in)=xplus;
				*(map_in+xplus)=*index_in;
			}

			// If any of the neighboring spins became inactive, disable them.
			if (x>0 && *(map_out+xminus)!=0 && *(state_out+xminus)==0)
			{
				*(index_out+*(map_out+xminus))=0;
				holes_out[holes_out_count++]=*(map_out+xminus);
				*(map_out+xminus)=0;
			}
			if (x<xlen-1 && *(map_out+xplus)!=0 && *(state_out+xplus)==0)
			{
				*(index_out+*(map_out+xplus))=0;
				holes_out[holes_out_count++]=*(map_out+xplus);
				*(map_out+xplus)=0;
			}
		}

		// Fill in holes in the active spins array for heights that can increase, if necessary.		
		holes_out_count--;
		while (holes_out_count>=0)
		{
			if (*(index_out+*index_out)!=0 || (*(index_out+*index_out)==0 && *map_out==*index_out))
			{
				*(index_out+holes_out[holes_out_count])=*(index_out+*index_out);
				*(map_out+*(index_out+*index_out))=holes_out[holes_out_count];
				*(index_out+*index_out)=0;
				holes_out[holes_out_count]=0;
			}
			else
			{
				for (a=0; a<2; a++)
				{
					if (holes_out[a]==*index_out)
					{
						for (b=a; b<2; b++)
						{
							holes_out[b]=holes_out[b+1];
						}
						break;
					}
				}
			}
			
			(*index_out)--;
			holes_out_count--;

			if (*index_out==0) break;
		}
		holes_out_count=0;

		// Fill in holes in the active spins array for heights that can decrease, if necessary.		
		holes_in_count--;
		while (holes_in_count>=0)
		{
			if (*(index_in+*index_in)!=0 || (*(index_in+*index_in)==0 && *map_in==*index_in))
			{
				*(index_in+holes_in[holes_in_count])=*(index_in+*index_in);
				*(map_in+*(index_in+*index_in))=holes_in[holes_in_count];
				*(index_in+*index_in)=0;
				holes_in[holes_in_count]=0;
			}
			else
			{
				for (a=0; a<2; a++)
				{
					if (holes_in[a]==*index_in)
					{
						for (b=a; b<2; b++)
						{
							holes_in[b]=holes_in[b+1];
						}
						break;
					}
				}
			}
			
			(*index_in)--;
			holes_in_count--;

			if (*index_in==0) break;
		}
		holes_in_count=0;

		// Do intermediate processing.
		if (step!=0)
		{
			while (step[step_index]!=0 && step_index<step_size)
			{
				result=step[step_index++](command_run, 0, data, data_parameters, data_size, parameters);
				if (result==result_error) return result_error;
				else if (result==result_done) {evolve_continue=0; break;}
			}
			step_index=0;
		}

		parameters->move=0;
	}
	while (evolve_continue==1 &&
		((parameters->steps>0 && parameters->steps<parameters->maxsteps) ||
		(parameters->time>0 && parameters->time<parameters->maxtime)));
	//
	// The simulation stops if:
	// 	- the # of active spins is zero,
	// 	- the number of steps exceeds the maximum allowed number of steps, or
	// 	- the time exceeds the maximum allowed time.

	// Send 'end' to all functions in 'step'.
	if (step!=0)
	{
		while (step[step_index]!=0 && step_index<step_size)
		{
			if (step[step_index++](command_end, 0, data, data_parameters, data_size, parameters)==result_error) return result_error;
		}
		step_index=0;
	}

	return 0;
}

short int run2dnnn (short int (*step[])(), short int step_size, void *data[], void *data_parameters[], short int data_size, struct run2d_parameters *parameters)
{
	// Load all parameter values.
	struct rng_struct *rng_struct=parameters->rng_struct;
	int xlen=parameters->xlen;
	int *map_out=parameters->map_out;
	int *index_out=parameters->index_out;
	int *map_in=parameters->map_in;
	int *index_in=parameters->index_in;
	int *map_out_2=parameters->map_out_2;
	int *index_out_2=parameters->index_out_2;
	int *map_in_2=parameters->map_in_2;
	int *index_in_2=parameters->index_in_2;
	int *height=parameters->height;
	int *state_minus=parameters->state_minus;
	int *state_plus=parameters->state_plus;

	// These are used when updating the map and index arrays.
	int map_out_start[3];
	int map_in_start[3];
	int map_out_2_start[3];
	int map_in_2_start[3];
	int map_out_end[3];
	int map_in_end[3];
	int map_out_2_end[3];
	int map_in_2_end[3];

	// These are used when updating the map and index arrays.
	int spin_to_check, spin_to_check_position;

	double prob_outer_corner_flips=0.5;
	double prob_inner_corner_flips=0.5;

	// Adjust the rates properly for the diagonal ferromagnetic interactions.
	double prob_outer_corner_2_flips=(parameters->rate_factor)*prob_outer_corner_flips;
	double prob_inner_corner_2_flips=(parameters->rate_factor)*prob_inner_corner_flips;

	// Rescale the rates so they add up to 1.
	prob_outer_corner_flips/=(double)(1+(parameters->rate_factor));
	prob_inner_corner_flips/=(double)(1+(parameters->rate_factor));
	prob_outer_corner_2_flips/=(double)(1+(parameters->rate_factor));
	prob_inner_corner_2_flips/=(double)(1+(parameters->rate_factor));

	// Adjust the total rate of all moves.
	prob_outer_corner_flips*=(double)(parameters->time_factor);
	prob_inner_corner_flips*=(double)(parameters->time_factor);
	prob_outer_corner_2_flips*=(double)(parameters->time_factor);
	prob_inner_corner_2_flips*=(double)(parameters->time_factor);

	short int result, step_index=0, evolve_continue=1;
	
	// Contains the largest number that can be produced by the RNG plus 1.
	long double largest_random_number_plus_1;
	
	// The largest random number that can be generated plus 1 is 2^64.
	largest_random_number_plus_1=(long double)pow(2,16);
	largest_random_number_plus_1*=(long double)pow(2,16);
	largest_random_number_plus_1*=(long double)pow(2,16);
	largest_random_number_plus_1*=(long double)pow(2,16);

	// A random number between 0 inclusive and 1 exclusive is stored here.
	long double random_number;
	
	int a, b, i, j;

	int x;

	int xminus;
	int xplus;

	int area=xlen;

	int holes_out[3]={};
	int holes_out_count=0;
	int holes_in[3]={};
	int holes_in_count=0;
	int holes_out_2[3]={};
	int holes_out_2_count=0;
	int holes_in_2[3]={};
	int holes_in_2_count=0;

	// Send 'begin' to all functions in 'step'.
	if (step!=0)
	{
		while (step[step_index]!=0 && step_index<step_size)
		{
			if (step[step_index++](command_begin, 0, data, data_parameters, data_size, parameters)==result_error) return result_error;
		}
		step_index=0;
	}

	parameters->coordinate=0;
	parameters->move=0;
	
	// If both 'maxsteps' and 'maxtime' are zero, then there is nothing to do.
	if (parameters->maxsteps==0 && parameters->maxtime==0) return 0;
	
	// If the numbers of outer and inner corners are both zero, then there is nothing to do.
	if (*index_out==0 && *index_in==0 && *index_out_2==0 && *index_in_2==0) return 0;

	do
	{
		// Increment the number of steps.
		(parameters->steps)++;

		// Update the time elapsed.  The time increment is drawn from an
		// exponential distribution.
		rng_struct->rng_next(rng_struct);
		random_number=(rng_struct->current_double);
		(parameters->time)+=(double)(-log(1-random_number)/((*index_out)*prob_outer_corner_flips+(*index_in)*prob_inner_corner_flips+(*index_out_2)*prob_outer_corner_2_flips+(*index_in_2)*prob_inner_corner_2_flips));

		// This random number is used to determine whether the flipped spin is an outer or inner corner.
		rng_struct->rng_next(rng_struct);
		random_number=(rng_struct->current_double);
		
		// Check if an outer or inner corner is to be flipped.
		if (random_number<((*index_out)*prob_outer_corner_flips+(*index_out_2)*prob_outer_corner_2_flips)/(((*index_out)*prob_outer_corner_flips+(*index_in)*prob_inner_corner_flips+(*index_out_2)*prob_outer_corner_2_flips+(*index_in_2)*prob_inner_corner_2_flips)))
		{
			// Check if an energy-lowering or energy-preserving flip is to be done.
			rng_struct->rng_next(rng_struct);
			random_number=(rng_struct->current_double);

			if (random_number<(*index_out)*prob_outer_corner_flips/((*index_out)*prob_outer_corner_flips+(*index_out_2)*prob_outer_corner_2_flips))
			{
				rng_struct->rng_next(rng_struct);
				random_number=(rng_struct->current_double);
			
				j=1+(int)((*index_out)*random_number);
				
				x=*(index_out+j);
			}
			else
			{
				rng_struct->rng_next(rng_struct);
				random_number=(rng_struct->current_double);
			
				j=1+(int)((*index_out_2)*random_number);
				
				x=*(index_out_2+j);
			}

			// Increase the selected height.
			(*(height+x))++;
			
			if (x>0) (*(state_minus+x))--;
			if (x<xlen-1) (*(state_plus+x))--;

			if (x<xlen-1) (*(state_minus+(x+1)))++;
			if (x>0) (*(state_plus+(x-1)))++;

			// Save info on the spin that flipped.
			parameters->coordinate=x;
			parameters->move=2;
		}
		else
		{
			// Check if an energy-lowering or energy-preserving flip is to be done.
			rng_struct->rng_next(rng_struct);
			random_number=(rng_struct->current_double);

			if (random_number<(*index_in)*prob_inner_corner_flips/((*index_in)*prob_inner_corner_flips+(*index_in_2)*prob_inner_corner_2_flips))
			{
				rng_struct->rng_next(rng_struct);
				random_number=(rng_struct->current_double);
			
				j=1+(int)((*index_in)*random_number);
				
				x=*(index_in+j);
			}
			else
			{
				rng_struct->rng_next(rng_struct);
				random_number=(rng_struct->current_double);
			
				j=1+(int)((*index_in_2)*random_number);
				
				x=*(index_in_2+j);
			}

			// Decrease the selected height.
			(*(height+x))--;

			if (x>0) (*(state_minus+x))++;
			if (x<xlen-1) (*(state_plus+x))++;

			if (x<xlen-1) (*(state_minus+(x+1)))--;
			if (x>0) (*(state_plus+(x-1)))--;

			// Save info on the spin that flipped.
			parameters->coordinate=x;
			parameters->move=1;
		}

		// Save the starting types of the current spin and its two neighboring spins.
		if (*(map_out+x)>0) map_out_start[0]=1; else map_out_start[0]=0;
		if (*(map_in+x)>0) map_in_start[0]=1; else map_in_start[0]=0;
		if (*(map_out_2+x)>0) map_out_2_start[0]=1; else map_out_2_start[0]=0;
		if (*(map_in_2+x)>0) map_in_2_start[0]=1; else map_in_2_start[0]=0;
		if (x>0 && *(map_out+(x-1))>0) map_out_start[1]=1; else map_out_start[1]=0;
		if (x>0 && *(map_in+(x-1))>0) map_in_start[1]=1; else map_in_start[1]=0;
		if (x>0 && *(map_out_2+(x-1))>0) map_out_2_start[1]=1; else map_out_2_start[1]=0;
		if (x>0 && *(map_in_2+(x-1))>0) map_in_2_start[1]=1; else map_in_2_start[1]=0;
		if (x<xlen-1 && *(map_out+(x+1))>0) map_out_start[2]=1; else map_out_start[2]=0;
		if (x<xlen-1 && *(map_in+(x+1))>0) map_in_start[2]=1; else map_in_start[2]=0;
		if (x<xlen-1 && *(map_out_2+(x+1))>0) map_out_2_start[2]=1; else map_out_2_start[2]=0;
		if (x<xlen-1 && *(map_in_2+(x+1))>0) map_in_2_start[2]=1; else map_in_2_start[2]=0;

		// Save the ending types of the current spin and its two neighboring spins.
		if ((*(state_minus+x)>1 && *(state_plus+x)<0) || (*(state_minus+x)<0 && *(state_plus+x)>1) || (*(state_minus+x)==1 && *(state_plus+x)==0) || (*(state_minus+x)==0 && *(state_plus+x)==1)) map_out_end[0]=1; else map_out_end[0]=0;
		if ((*(state_minus+x)>0 && *(state_plus+x)<-1) || (*(state_minus+x)<-1 && *(state_plus+x)>0) || (*(state_minus+x)==0 && *(state_plus+x)==-1) || (*(state_minus+x)==-1 && *(state_plus+x)==0)) map_in_end[0]=1; else map_in_end[0]=0;
		if ((*(state_minus+x)>1 && *(state_plus+x)==0) || (*(state_minus+x)==0 && *(state_plus+x)>1) || (*(state_minus+x)>0 && *(state_plus+x)>0)) map_out_2_end[0]=1; else map_out_2_end[0]=0;
		if ((*(state_minus+x)==0 && *(state_plus+x)<-1) || (*(state_minus+x)<-1 && *(state_plus+x)==0)) map_in_2_end[0]=1; else map_in_2_end[0]=0;
		if (x>0 && ((*(state_minus+(x-1))>1 && *(state_plus+(x-1))<0) || (*(state_minus+(x-1))<0 && *(state_plus+(x-1))>1) || (*(state_minus+(x-1))==1 && *(state_plus+(x-1))==0) || (*(state_minus+(x-1))==0 && *(state_plus+(x-1))==1))) map_out_end[1]=1; else map_out_end[1]=0;
		if (x>0 && ((*(state_minus+(x-1))>0 && *(state_plus+(x-1))<-1) || (*(state_minus+(x-1))<-1 && *(state_plus+(x-1))>0) || (*(state_minus+(x-1))==0 && *(state_plus+(x-1))==-1) || (*(state_minus+(x-1))==-1 && *(state_plus+(x-1))==0))) map_in_end[1]=1; else map_in_end[1]=0;
		if (x>0 && ((*(state_minus+(x-1))>1 && *(state_plus+(x-1))==0) || (*(state_minus+(x-1))==0 && *(state_plus+(x-1))>1) || (*(state_minus+(x-1))>0 && *(state_plus+(x-1))>0))) map_out_2_end[1]=1; else map_out_2_end[1]=0;
		if (x>0 && ((*(state_minus+(x-1))==0 && *(state_plus+(x-1))<-1) || (*(state_minus+(x-1))<-1 && *(state_plus+(x-1))==0))) map_in_2_end[1]=1; else map_in_2_end[1]=0;
		if (x<xlen-1 && ((*(state_minus+(x+1))>1 && *(state_plus+(x+1))<0) || (*(state_minus+(x+1))<0 && *(state_plus+(x+1))>1) || (*(state_minus+(x+1))==1 && *(state_plus+(x+1))==0) || (*(state_minus+(x+1))==0 && *(state_plus+(x+1))==1))) map_out_end[2]=1; else map_out_end[2]=0;
		if (x<xlen-1 && ((*(state_minus+(x+1))>0 && *(state_plus+(x+1))<-1) || (*(state_minus+(x+1))<-1 && *(state_plus+(x+1))>0) || (*(state_minus+(x+1))==0 && *(state_plus+(x+1))==-1) || (*(state_minus+(x+1))==-1 && *(state_plus+(x+1))==0))) map_in_end[2]=1; else map_in_end[2]=0;
		if (x<xlen-1 && ((*(state_minus+(x+1))>1 && *(state_plus+(x+1))==0) || (*(state_minus+(x+1))==0 && *(state_plus+(x+1))>1) || (*(state_minus+(x+1))>0 && *(state_plus+(x+1))>0))) map_out_2_end[2]=1; else map_out_2_end[2]=0;
		if (x<xlen-1 && ((*(state_minus+(x+1))==0 && *(state_plus+(x+1))<-1) || (*(state_minus+(x+1))<-1 && *(state_plus+(x+1))==0))) map_in_2_end[2]=1; else map_in_2_end[2]=0;

		// Update the map and index arrays.
		for (spin_to_check=0; spin_to_check<3; spin_to_check++)
		{
			if (spin_to_check==0) spin_to_check_position=x;
			else if (x>0 && spin_to_check==1) spin_to_check_position=x-1;
			else if (x<xlen-1 && spin_to_check==2) spin_to_check_position=x+1;
			else continue;

			if (map_out_start[spin_to_check]==1 && map_out_end[spin_to_check]==0)
			{
				*(index_out+*(map_out+spin_to_check_position))=0;
				holes_out[holes_out_count++]=*(map_out+spin_to_check_position);
				*(map_out+spin_to_check_position)=0;
			}
			else if (map_out_start[spin_to_check]==0 && map_out_end[spin_to_check]==1)
			{
				(*index_out)++;
				*(index_out+*index_out)=spin_to_check_position;
				*(map_out+spin_to_check_position)=*index_out;
			}
			if (map_in_start[spin_to_check]==1 && map_in_end[spin_to_check]==0)
			{
				*(index_in+*(map_in+spin_to_check_position))=0;
				holes_in[holes_in_count++]=*(map_in+spin_to_check_position);
				*(map_in+spin_to_check_position)=0;
			}
			else if (map_in_start[spin_to_check]==0 && map_in_end[spin_to_check]==1)
			{
				(*index_in)++;
				*(index_in+*index_in)=spin_to_check_position;
				*(map_in+spin_to_check_position)=*index_in;
			}
			if (map_out_2_start[spin_to_check]==1 && map_out_2_end[spin_to_check]==0)
			{
				*(index_out_2+*(map_out_2+spin_to_check_position))=0;
				holes_out_2[holes_out_2_count++]=*(map_out_2+spin_to_check_position);
				*(map_out_2+spin_to_check_position)=0;
			}
			else if (map_out_2_start[spin_to_check]==0 && map_out_2_end[spin_to_check]==1)
			{
				(*index_out_2)++;
				*(index_out_2+*index_out_2)=spin_to_check_position;
				*(map_out_2+spin_to_check_position)=*index_out_2;
			}
			if (map_in_2_start[spin_to_check]==1 && map_in_2_end[spin_to_check]==0)
			{
				*(index_in_2+*(map_in_2+spin_to_check_position))=0;
				holes_in_2[holes_in_2_count++]=*(map_in_2+spin_to_check_position);
				*(map_in_2+spin_to_check_position)=0;
			}
			else if (map_in_2_start[spin_to_check]==0 && map_in_2_end[spin_to_check]==1)
			{
				(*index_in_2)++;
				*(index_in_2+*index_in_2)=spin_to_check_position;
				*(map_in_2+spin_to_check_position)=*index_in_2;
			}
		}

		// Fill in holes in the active spins array for heights that can increase, if necessary.		

		holes_out_count--;
		while (holes_out_count>=0)
		{
			if (*(index_out+*index_out)!=0 || (*(index_out+*index_out)==0 && *map_out==*index_out))
			{
				*(index_out+holes_out[holes_out_count])=*(index_out+*index_out);
				*(map_out+*(index_out+*index_out))=holes_out[holes_out_count];
				*(index_out+*index_out)=0;
				holes_out[holes_out_count]=0;
			}
			else
			{
				for (a=0; a<2; a++)
				{
					if (holes_out[a]==*index_out)
					{
						for (b=a; b<2; b++)
						{
							holes_out[b]=holes_out[b+1];
						}
						break;
					}
				}
			}

			(*index_out)--;
			holes_out_count--;

			if (*index_out==0) break;
		}
		holes_out_count=0;

		holes_out_2_count--;
		while (holes_out_2_count>=0)
		{
			if (*(index_out_2+*index_out_2)!=0 || (*(index_out_2+*index_out_2)==0 && *map_out_2==*index_out_2))
			{
				*(index_out_2+holes_out_2[holes_out_2_count])=*(index_out_2+*index_out_2);
				*(map_out_2+*(index_out_2+*index_out_2))=holes_out_2[holes_out_2_count];
				*(index_out_2+*index_out_2)=0;
				holes_out_2[holes_out_2_count]=0;
			}
			else
			{
				for (a=0; a<2; a++)
				{
					if (holes_out_2[a]==*index_out_2)
					{
						for (b=a; b<2; b++)
						{
							holes_out_2[b]=holes_out_2[b+1];
						}
						break;
					}
				}
			}
			
			(*index_out_2)--;
			holes_out_2_count--;

			if (*index_out_2==0) break;
		}
		holes_out_2_count=0;

		// Fill in holes in the active spins array for heights that can decrease, if necessary.		

		holes_in_count--;
		while (holes_in_count>=0)
		{
			if (*(index_in+*index_in)!=0 || (*(index_in+*index_in)==0 && *map_in==*index_in))
			{
				*(index_in+holes_in[holes_in_count])=*(index_in+*index_in);
				*(map_in+*(index_in+*index_in))=holes_in[holes_in_count];
				*(index_in+*index_in)=0;
				holes_in[holes_in_count]=0;
			}
			else
			{
				for (a=0; a<2; a++)
				{
					if (holes_in[a]==*index_in)
					{
						for (b=a; b<2; b++)
						{
							holes_in[b]=holes_in[b+1];
						}
						break;
					}
				}
			}
			
			(*index_in)--;
			holes_in_count--;

			if (*index_in==0) break;
		}
		holes_in_count=0;
	
		holes_in_2_count--;
		while (holes_in_2_count>=0)
		{
			if (*(index_in_2+*index_in_2)!=0 || (*(index_in_2+*index_in_2)==0 && *map_in_2==*index_in_2))
			{
				*(index_in_2+holes_in_2[holes_in_2_count])=*(index_in_2+*index_in_2);
				*(map_in_2+*(index_in_2+*index_in_2))=holes_in_2[holes_in_2_count];
				*(index_in_2+*index_in_2)=0;
				holes_in_2[holes_in_2_count]=0;
			}
			else
			{
				for (a=0; a<2; a++)
				{
					if (holes_in_2[a]==*index_in_2)
					{
						for (b=a; b<2; b++)
						{
							holes_in_2[b]=holes_in_2[b+1];
						}
						break;
					}
				}
			}
			
			(*index_in_2)--;
			holes_in_2_count--;

			if (*index_in_2==0) break;
		}
		holes_in_2_count=0;
	
		// Do intermediate processing.
		if (step!=0)
		{
			while (step[step_index]!=0 && step_index<step_size)
			{
				result=step[step_index++](command_run, 0, data, data_parameters, data_size, parameters);
				if (result==result_error) return result_error;
				else if (result==result_done) {evolve_continue=0; break;}
			}
			step_index=0;
		}

		parameters->move=0;
	}
	while (evolve_continue==1 &&
	(*index_out>0 || *index_out_2>0 || *index_in>0 || *index_in_2>0) &&
	((parameters->steps>0 && parameters->steps<parameters->maxsteps) ||
	(parameters->time>0 && parameters->time<parameters->maxtime)));
	//
	// The simulation stops if:
	// 	- the # of active spins is zero,
	// 	- the number of steps exceeds the maximum allowed number of steps, or
	// 	- the time exceeds the maximum allowed time.

	// Send 'end' to all functions in 'step'.
	if (step!=0)
	{
		while (step[step_index]!=0 && step_index<step_size)
		{
			if (step[step_index++](command_end, 0, data, data_parameters, data_size, parameters)==result_error) return result_error;
		}
		step_index=0;
	}

	return 0;
}

short int run3d (short int (*step[])(), short int step_size, void *data[], void *data_parameters[], short int data_size, struct run_parameters *parameters)
{
	// Load all parameter values.
	struct rng_struct *rng_struct=parameters->rng_struct;
	int xlen=parameters->xlen;
	int ylen=parameters->ylen;
	int *map_out=parameters->map_out;
	int *index_out=parameters->index_out;
	int *map_in=parameters->map_in;
	int *index_in=parameters->index_in;
	int *height_initial=parameters->height_initial;
	int *height=parameters->height;
	int *statex_out_initial=parameters->statex_out_initial;
	int *statex_out=parameters->statex_out;
	int *statex_in_initial=parameters->statex_in_initial;
	int *statex_in=parameters->statex_in;
	int *statey_out_initial=parameters->statey_out_initial;
	int *statey_out=parameters->statey_out;
	int *statey_in_initial=parameters->statey_in_initial;
	int *statey_in=parameters->statey_in;

	short int result, step_index=0, evolve_continue=1;
	
	// Contains the largest number that can be produced by the RNG plus 1.
	long double largest_random_number_plus_1;
	
	// The largest random number that can be generated plus 1 is 2^64.
	largest_random_number_plus_1=(long double)pow(2,16);
	largest_random_number_plus_1*=(long double)pow(2,16);
	largest_random_number_plus_1*=(long double)pow(2,16);
	largest_random_number_plus_1*=(long double)pow(2,16);

	// A random number between 0 inclusive and 1 exclusive is stored here.
	long double random_number;
	
	int a, b, i, j;

	int x, y;

	int xminus;
	int xplus;
	int yminus;
	int yplus;

	int area=xlen*ylen;

	int holes_out[5]={};
	int holes_out_count=0;
	int holes_in[5]={};
	int holes_in_count=0;
	
	for (i=0; i<area; i++)
	{
		*(index_out+i)=0;
		*(map_out+i)=0;
		*(index_in+i)=0;
		*(map_in+i)=0;
	}

	// Determine which spins are active.
	for (i=0; i<area; i++)
	{
		// Check if the current height can increase.
		if (*(statex_out_initial+i)>0 && *(statey_out_initial+i)>0)
		{
			(*index_out)++;
			*(index_out+*index_out)=i;
			*(map_out+i)=*index_out;
		}

		// Check if the current height can decrease.
		if (*(statex_in_initial+i)>0 && *(statey_in_initial+i)>0)
		{
			(*index_in)++;
			*(index_in+*index_in)=i;
			*(map_in+i)=*index_in;
		}
	}

	memcpy (height, height_initial, sizeof(int)*area);
	memcpy (statex_out, statex_out_initial, sizeof(int)*area);
	memcpy (statex_in, statex_in_initial, sizeof(int)*area);
	memcpy (statey_out, statey_out_initial, sizeof(int)*area);
	memcpy (statey_in, statey_in_initial, sizeof(int)*area);

	// Send 'begin' to all functions in 'step'.
	if (step!=0)
	{
		while (step[step_index]!=0 && step_index<step_size)
		{
			if (step[step_index++](command_begin, 0, data, data_parameters, data_size, parameters)==result_error) return result_error;
		}
		step_index=0;
	}

	parameters->steps=0;
	parameters->time=0;
	
	parameters->coordinate=0;
	parameters->move=0;
	
	// If both 'maxsteps' and 'maxtime' are zero, then there is nothing to do.
	if (parameters->maxsteps==0 && parameters->maxtime==0) return 0;
	
	// If the numbers of outer and inner corners are both zero, then there is nothing to do.
	if (*index_out==0 && *index_in==0) return 0;

	do
	{
		// Increment the number of steps.
		(parameters->steps)++;

		// Update the time elapsed.  The time increment is drawn from an
		// exponential distribution.
		rng_struct->rng_next(rng_struct);
		random_number=(rng_struct->current_double);
		(parameters->time)+=(double)(-log(1-random_number)/(*index_out+*index_in));
		
		// This random number is used to determine whether the flipped spin is an outer or inner corner.
		rng_struct->rng_next(rng_struct);
		random_number=(rng_struct->current_double);

		if (random_number<*index_out/(long double)(*index_out+*index_in))
		{
			rng_struct->rng_next(rng_struct);
			random_number=(rng_struct->current_double);

			j=1+(int)((*index_out)*random_number);
			
			a=*(index_out+j);

			x=a%xlen;
			y=a/xlen;

			// Determine the coordinates of the neighboring spins, accounting for the boundary conditions.
			if (x==0) xminus=xlen-1;
			else xminus=x-1;
			if (x==xlen-1) xplus=0;
			else xplus=x+1;
			if (y==0) yminus=ylen-1;
			else yminus=y-1;
			if (y==ylen-1) yplus=0;
			else yplus=y+1;

			// Update the state arrays.
			if (x>0 && *(height+a)==*(height+xminus+y*xlen))
			{
				(*(statex_in+a))++;
				(*(statex_out+xminus+y*xlen))++;
			}
			else if (x>0 && *(height+a)==*(height+xminus+y*xlen)-1)
			{
				(*(statex_out+a))--;
				(*(statex_in+xminus+y*xlen))--;
			}
			if (x<xlen-1 && *(height+a)==*(height+xplus+y*xlen))
			{
				(*(statex_in+a))++;
				(*(statex_out+xplus+y*xlen))++;
			}
			else if (x<xlen-1 && *(height+a)==*(height+xplus+y*xlen)-1)
			{
				(*(statex_out+a))--;
				(*(statex_in+xplus+y*xlen))--;
			}
			if (y>0 && *(height+a)==*(height+x+yminus*xlen))
			{
				(*(statey_in+a))++;
				(*(statey_out+x+yminus*xlen))++;
			}
			else if (y>0 && *(height+a)==*(height+x+yminus*xlen)-1)
			{
				(*(statey_out+a))--;
				(*(statey_in+x+yminus*xlen))--;
			}
			if (y<ylen-1 && *(height+a)==*(height+x+yplus*xlen))
			{
				(*(statey_in+a))++;
				(*(statey_out+x+yplus*xlen))++;
			}
			else if (y<ylen-1 && *(height+a)==*(height+x+yplus*xlen)-1)
			{
				(*(statey_out+a))--;
				(*(statey_in+x+yplus*xlen))--;
			}

			// Increase the selected height.
			(*(height+a))++;

			// Save info on the spin that flipped.
			parameters->coordinate=a;
			parameters->move=2;

			// If the flipped spin became active, enable it.
			if (*(map_in+a)==0 && *(statex_in+a)>0 && *(statey_in+a)>0)
			{
				(*index_in)++;
				*(index_in+*index_in)=a;
				*(map_in+a)=*index_in;
			}
			// If the flipped spin became inactive, disable it.
			if (*(map_out+a)!=0 && (*(statex_out+a)==0 || *(statey_out+a)==0))
			{
				*(index_out+j)=0;
				holes_out[holes_out_count++]=j;
				*(map_out+a)=0;
			}

			// If any of the neighboring spins became active, enable them.
			if (x>0 && *(map_out+xminus+y*xlen)==0 && *(statex_out+xminus+y*xlen)>0 && *(statey_out+xminus+y*xlen)>0)
			{
				(*index_out)++;
				*(index_out+*index_out)=xminus+y*xlen;
				*(map_out+xminus+y*xlen)=*index_out;
			}
			if (x<xlen-1 && *(map_out+xplus+y*xlen)==0 && *(statex_out+xplus+y*xlen)>0 && *(statey_out+xplus+y*xlen)>0)
			{
				(*index_out)++;
				*(index_out+*index_out)=xplus+y*xlen;
				*(map_out+xplus+y*xlen)=*index_out;
			}
			if (y>0 && *(map_out+x+yminus*xlen)==0 && *(statex_out+x+yminus*xlen)>0 && *(statey_out+x+yminus*xlen)>0)
			{
				(*index_out)++;
				*(index_out+*index_out)=x+yminus*xlen;
				*(map_out+x+yminus*xlen)=*index_out;
			}
			if (y<ylen-1 && *(map_out+x+yplus*xlen)==0 && *(statex_out+x+yplus*xlen)>0 && *(statey_out+x+yplus*xlen)>0)
			{
				(*index_out)++;
				*(index_out+*index_out)=x+yplus*xlen;
				*(map_out+x+yplus*xlen)=*index_out;
			}

			// If any of the neighboring spins became inactive, disable them.
			if (x>0 && *(map_in+xminus+y*xlen)!=0 && (*(statex_in+xminus+y*xlen)==0 || *(statey_in+xminus+y*xlen)==0))
			{
				*(index_in+*(map_in+xminus+y*xlen))=0;
				holes_in[holes_in_count++]=*(map_in+xminus+y*xlen);
				*(map_in+xminus+y*xlen)=0;
			}
			if (x<xlen-1 && *(map_in+xplus+y*xlen)!=0 && (*(statex_in+xplus+y*xlen)==0 || *(statey_in+xplus+y*xlen)==0))
			{
				*(index_in+*(map_in+xplus+y*xlen))=0;
				holes_in[holes_in_count++]=*(map_in+xplus+y*xlen);
				*(map_in+xplus+y*xlen)=0;
			}
			if (y>0 && *(map_in+x+yminus*xlen)!=0 && (*(statex_in+x+yminus*xlen)==0 || *(statey_in+x+yminus*xlen)==0))
			{
				*(index_in+*(map_in+x+yminus*xlen))=0;
				holes_in[holes_in_count++]=*(map_in+x+yminus*xlen);
				*(map_in+x+yminus*xlen)=0;
			}
			if (y<ylen-1 && *(map_in+x+yplus*xlen)!=0 && (*(statex_in+x+yplus*xlen)==0 || *(statey_in+x+yplus*xlen)==0))
			{
				*(index_in+*(map_in+x+yplus*xlen))=0;
				holes_in[holes_in_count++]=*(map_in+x+yplus*xlen);
				*(map_in+x+yplus*xlen)=0;
			}
		}
		else
		{
			rng_struct->rng_next(rng_struct);
			random_number=(rng_struct->current_double);

			j=1+(int)((*index_in)*random_number);
			
			a=*(index_in+j);

			x=a%xlen;
			y=a/xlen;

			// Determine the coordinates of the neighboring spins, accounting for the boundary conditions.
			if (x==0) xminus=xlen-1;
			else xminus=x-1;
			if (x==xlen-1) xplus=0;
			else xplus=x+1;
			if (y==0) yminus=ylen-1;
			else yminus=y-1;
			if (y==ylen-1) yplus=0;
			else yplus=y+1;

			// Update the state arrays.
			if (x>0 && *(height+a)==*(height+xminus+y*xlen))
			{
				(*(statex_out+a))++;
				(*(statex_in+xminus+y*xlen))++;
			}
			else if (x>0 && *(height+a)==*(height+xminus+y*xlen)+1)
			{
				(*(statex_in+a))--;
				(*(statex_out+xminus+y*xlen))--;
			}
			if (x<xlen-1 && *(height+a)==*(height+xplus+y*xlen))
			{
				(*(statex_out+a))++;
				(*(statex_in+xplus+y*xlen))++;
			}
			else if (x<xlen-1 && *(height+a)==*(height+xplus+y*xlen)+1)
			{
				(*(statex_in+a))--;
				(*(statex_out+xplus+y*xlen))--;
			}
			if (y>0 && *(height+a)==*(height+x+yminus*xlen))
			{
				(*(statey_out+a))++;
				(*(statey_in+x+yminus*xlen))++;
			}
			else if (y>0 && *(height+a)==*(height+x+yminus*xlen)+1)
			{
				(*(statey_in+a))--;
				(*(statey_out+x+yminus*xlen))--;
			}
			if (y<ylen-1 && *(height+a)==*(height+x+yplus*xlen))
			{
				(*(statey_out+a))++;
				(*(statey_in+x+yplus*xlen))++;
			}
			else if (y<ylen-1 && *(height+a)==*(height+x+yplus*xlen)+1)
			{
				(*(statey_in+a))--;
				(*(statey_out+x+yplus*xlen))--;
			}

			// Decrease the selected height.
			(*(height+a))--;

			// Save info on the spin that flipped.
			parameters->coordinate=a;
			parameters->move=1;

			// If the flipped spin became active, enable it.
			if (*(map_out+a)==0 && *(statex_out+a)>0 && *(statey_out+a)>0)
			{
				(*index_out)++;
				*(index_out+*index_out)=a;
				*(map_out+a)=*index_out;
			}
			// If the flipped spin became inactive, disable it.
			if (*(map_in+a)!=0 && (*(statex_in+a)==0 || *(statey_in+a)==0))
			{
				*(index_in+j)=0;
				holes_in[holes_in_count++]=j;
				*(map_in+a)=0;
			}

			// If any of the neighboring spins became active, enable them.
			if (x>0 && *(map_in+xminus+y*xlen)==0 && *(statex_in+xminus+y*xlen)>0 && *(statey_in+xminus+y*xlen)>0)
			{
				(*index_in)++;
				*(index_in+*index_in)=xminus+y*xlen;
				*(map_in+xminus+y*xlen)=*index_in;
			}
			if (x<xlen-1 && *(map_in+xplus+y*xlen)==0 && *(statex_in+xplus+y*xlen)>0 && *(statey_in+xplus+y*xlen)>0)
			{
				(*index_in)++;
				*(index_in+*index_in)=xplus+y*xlen;
				*(map_in+xplus+y*xlen)=*index_in;
			}
			if (y>0 && *(map_in+x+yminus*xlen)==0 && *(statex_in+x+yminus*xlen)>0 && *(statey_in+x+yminus*xlen)>0)
			{
				(*index_in)++;
				*(index_in+*index_in)=x+yminus*xlen;
				*(map_in+x+yminus*xlen)=*index_in;
			}
			if (y<ylen-1 && *(map_in+x+yplus*xlen)==0 && *(statex_in+x+yplus*xlen)>0 && *(statey_in+x+yplus*xlen)>0)
			{
				(*index_in)++;
				*(index_in+*index_in)=x+yplus*xlen;
				*(map_in+x+yplus*xlen)=*index_in;
			}

			// If any of the neighboring spins became inactive, disable them.
			if (x>0 && *(map_out+xminus+y*xlen)!=0 && (*(statex_out+xminus+y*xlen)==0 || *(statey_out+xminus+y*xlen)==0))
			{
				*(index_out+*(map_out+xminus+y*xlen))=0;
				holes_out[holes_out_count++]=*(map_out+xminus+y*xlen);
				*(map_out+xminus+y*xlen)=0;
			}
			if (x<xlen-1 && *(map_out+xplus+y*xlen)!=0 && (*(statex_out+xplus+y*xlen)==0 || *(statey_out+xplus+y*xlen)==0))
			{
				*(index_out+*(map_out+xplus+y*xlen))=0;
				holes_out[holes_out_count++]=*(map_out+xplus+y*xlen);
				*(map_out+xplus+y*xlen)=0;
			}
			if (y>0 && *(map_out+x+yminus*xlen)!=0 && (*(statex_out+x+yminus*xlen)==0 || *(statey_out+x+yminus*xlen)==0))
			{
				*(index_out+*(map_out+x+yminus*xlen))=0;
				holes_out[holes_out_count++]=*(map_out+x+yminus*xlen);
				*(map_out+x+yminus*xlen)=0;
			}
			if (y<ylen-1 && *(map_out+x+yplus*xlen)!=0 && (*(statex_out+x+yplus*xlen)==0 || *(statey_out+x+yplus*xlen)==0))
			{
				*(index_out+*(map_out+x+yplus*xlen))=0;
				holes_out[holes_out_count++]=*(map_out+x+yplus*xlen);
				*(map_out+x+yplus*xlen)=0;
			}
		}

		// Fill in holes in the active spins array for heights that can increase, if necessary.		
		holes_out_count--;
		while (holes_out_count>=0)
		{
			if (*(index_out+*index_out)!=0 || (*(index_out+*index_out)==0 && *map_out==*index_out))
			{
				*(index_out+holes_out[holes_out_count])=*(index_out+*index_out);
				*(map_out+*(index_out+*index_out))=holes_out[holes_out_count];
				*(index_out+*index_out)=0;
				holes_out[holes_out_count]=0;
			}
			else
			{
				for (a=0; a<4; a++)
				{
					if (holes_out[a]==*index_out)
					{
						for (b=a; b<4; b++)
						{
							holes_out[b]=holes_out[b+1];
						}
						break;
					}
				}
			}
			
			(*index_out)--;
			holes_out_count--;

			if (*index_out==0) break;
		}
		holes_out_count=0;

		// Fill in holes in the active spins array for heights that can decrease, if necessary.		
		holes_in_count--;
		while (holes_in_count>=0)
		{
			if (*(index_in+*index_in)!=0 || (*(index_in+*index_in)==0 && *map_in==*index_in))
			{
				*(index_in+holes_in[holes_in_count])=*(index_in+*index_in);
				*(map_in+*(index_in+*index_in))=holes_in[holes_in_count];
				*(index_in+*index_in)=0;
				holes_in[holes_in_count]=0;
			}
			else
			{
				for (a=0; a<4; a++)
				{
					if (holes_in[a]==*index_in)
					{
						for (b=a; b<4; b++)
						{
							holes_in[b]=holes_in[b+1];
						}
						break;
					}
				}
			}
			
			(*index_in)--;
			holes_in_count--;

			if (*index_in==0) break;
		}
		holes_in_count=0;
	
		// Do intermediate processing.
		if (step!=0)
		{
			while (step[step_index]!=0 && step_index<step_size)
			{
				result=step[step_index++](command_run, 0, data, data_parameters, data_size, parameters);
				if (result==result_error) return result_error;
				else if (result==result_done) {evolve_continue=0; break;}
			}
			step_index=0;
		}

		parameters->move=0;
	}
	while (evolve_continue==1 &&
		((parameters->steps>0 && parameters->steps<parameters->maxsteps) ||
		(parameters->time>0 && parameters->time<parameters->maxtime)));
	//
	// The simulation stops if:
	// 	- the # of active spins is zero,
	// 	- the number of steps exceeds the maximum allowed number of steps, or
	// 	- the time exceeds the maximum allowed time.

	// Send 'end' to all functions in 'step'.
	if (step!=0)
	{
		while (step[step_index]!=0 && step_index<step_size)
		{
			if (step[step_index++](command_end, 0, data, data_parameters, data_size, parameters)==result_error) return result_error;
		}
		step_index=0;
	}

	return 0;
}

short int run4d (short int (*step[])(), short int step_size, void *data[], void *data_parameters[], short int data_size, struct run_parameters_4d *parameters)
{
	// Load all parameter values.
	struct rng_struct *rng_struct=parameters->rng_struct;
	int xlen=parameters->xlen;
	int ylen=parameters->ylen;
	int qlen=parameters->qlen;
	int *map_out=parameters->map_out;
	int *index_out=parameters->index_out;
	int *map_in=parameters->map_in;
	int *index_in=parameters->index_in;
	int *height_initial=parameters->height_initial;
	int *height=parameters->height;
	int *statex_out_initial=parameters->statex_out_initial;
	int *statex_out=parameters->statex_out;
	int *statex_in_initial=parameters->statex_in_initial;
	int *statex_in=parameters->statex_in;
	int *statey_out_initial=parameters->statey_out_initial;
	int *statey_out=parameters->statey_out;
	int *statey_in_initial=parameters->statey_in_initial;
	int *statey_in=parameters->statey_in;
	int *stateq_out_initial=parameters->stateq_out_initial;
	int *stateq_out=parameters->stateq_out;
	int *stateq_in_initial=parameters->stateq_in_initial;
	int *stateq_in=parameters->stateq_in;

	short int result, step_index=0, evolve_continue=1;
	
	// Contains the largest number that can be produced by the RNG plus 1.
	long double largest_random_number_plus_1;
	
	// The largest random number that can be generated plus 1 is 2^64.
	largest_random_number_plus_1=(long double)pow(2,16);
	largest_random_number_plus_1*=(long double)pow(2,16);
	largest_random_number_plus_1*=(long double)pow(2,16);
	largest_random_number_plus_1*=(long double)pow(2,16);

	// A random number between 0 inclusive and 1 exclusive is stored here.
	long double random_number;
	
	int a, b, i, j;

	int x, y, q;

	int xminus;
	int xplus;
	int yminus;
	int yplus;
	int qminus;
	int qplus;

	int xylen=xlen*ylen;
	int xyqlen=xylen*qlen;

	int holes_out[7]={};
	int holes_out_count=0;
	int holes_in[7]={};
	int holes_in_count=0;
	
	for (i=0; i<xyqlen; i++)
	{
		*(index_out+i)=0;
		*(map_out+i)=0;
		*(index_in+i)=0;
		*(map_in+i)=0;
	}

	// Determine which spins are active.
	for (i=0; i<xyqlen; i++)
	{
		// Check if the current height can increase.
		if (*(statex_out_initial+i)>0 && *(statey_out_initial+i)>0 && *(stateq_out_initial+i)>0)
		{
			(*index_out)++;
			*(index_out+*index_out)=i;
			*(map_out+i)=*index_out;
		}

		// Check if the current height can decrease.
		if (*(statex_in_initial+i)>0 && *(statey_in_initial+i)>0 && *(stateq_in_initial+i)>0)
		{
			(*index_in)++;
			*(index_in+*index_in)=i;
			*(map_in+i)=*index_in;
		}
	}

	memcpy (height, height_initial, sizeof(int)*xyqlen);
	memcpy (statex_out, statex_out_initial, sizeof(int)*xyqlen);
	memcpy (statex_in, statex_in_initial, sizeof(int)*xyqlen);
	memcpy (statey_out, statey_out_initial, sizeof(int)*xyqlen);
	memcpy (statey_in, statey_in_initial, sizeof(int)*xyqlen);
	memcpy (stateq_out, stateq_out_initial, sizeof(int)*xyqlen);
	memcpy (stateq_in, stateq_in_initial, sizeof(int)*xyqlen);

	// Send 'begin' to all functions in 'step'.
	if (step!=0)
	{
		while (step[step_index]!=0 && step_index<step_size)
		{
			if (step[step_index++](command_begin, 0, data, data_parameters, data_size, parameters)==result_error) return result_error;
		}
		step_index=0;
	}

	parameters->steps=0;
	parameters->time=0;
	
	parameters->coordinate=0;
	parameters->move=0;
	
	// If both 'maxsteps' and 'maxtime' are zero, then there is nothing to do.
	if (parameters->maxsteps==0 && parameters->maxtime==0) return 0;
	
	// If the numbers of outer and inner corners are both zero, then there is nothing to do.
	if (*index_out==0 && *index_in==0) return 0;

	do
	{
		// Increment the number of steps.
		(parameters->steps)++;

		// Update the time elapsed.  The time increment is drawn from an
		// exponential distribution.
		rng_struct->rng_next(rng_struct);
		random_number=(rng_struct->current_double);
		(parameters->time)+=(double)(-log(1-random_number)/(*index_out+*index_in));
		
		// This random number is used to determine whether the flipped spin is an outer or inner corner.
		rng_struct->rng_next(rng_struct);
		random_number=(rng_struct->current_double);

		if (random_number<*index_out/(long double)(*index_out+*index_in))
		{
			rng_struct->rng_next(rng_struct);
			random_number=(rng_struct->current_double);

			j=1+(int)((*index_out)*random_number);
			
			a=*(index_out+j);

			x=a%xlen;
			y=(a/xlen)%ylen;
			q=a/xylen;

			// Determine the coordinates of the neighboring spins, accounting for the boundary conditions.
			if (x==0) xminus=xlen-1;
			else xminus=x-1;
			if (x==xlen-1) xplus=0;
			else xplus=x+1;
			if (y==0) yminus=ylen-1;
			else yminus=y-1;
			if (y==ylen-1) yplus=0;
			else yplus=y+1;
			if (q==0) qminus=qlen-1;
			else qminus=q-1;
			if (q==qlen-1) qplus=0;
			else qplus=q+1;

			// Update the state arrays.
			if (x>0 && *(height+a)==*(height+xminus+y*xlen+q*xylen))
			{
				(*(statex_in+a))++;
				(*(statex_out+xminus+y*xlen+q*xylen))++;
			}
			else if (x>0 && *(height+a)==*(height+xminus+y*xlen+q*xylen)-1)
			{
				(*(statex_out+a))--;
				(*(statex_in+xminus+y*xlen+q*xylen))--;
			}
			if (x<xlen-1 && *(height+a)==*(height+xplus+y*xlen+q*xylen))
			{
				(*(statex_in+a))++;
				(*(statex_out+xplus+y*xlen+q*xylen))++;
			}
			else if (x<xlen-1 && *(height+a)==*(height+xplus+y*xlen+q*xylen)-1)
			{
				(*(statex_out+a))--;
				(*(statex_in+xplus+y*xlen+q*xylen))--;
			}
			if (y>0 && *(height+a)==*(height+x+yminus*xlen+q*xylen))
			{
				(*(statey_in+a))++;
				(*(statey_out+x+yminus*xlen+q*xylen))++;
			}
			else if (y>0 && *(height+a)==*(height+x+yminus*xlen+q*xylen)-1)
			{
				(*(statey_out+a))--;
				(*(statey_in+x+yminus*xlen+q*xylen))--;
			}
			if (y<ylen-1 && *(height+a)==*(height+x+yplus*xlen+q*xylen))
			{
				(*(statey_in+a))++;
				(*(statey_out+x+yplus*xlen+q*xylen))++;
			}
			else if (y<ylen-1 && *(height+a)==*(height+x+yplus*xlen+q*xylen)-1)
			{
				(*(statey_out+a))--;
				(*(statey_in+x+yplus*xlen+q*xylen))--;
			}
			if (q>0 && *(height+a)==*(height+x+y*xlen+qminus*xylen))
			{
				(*(stateq_in+a))++;
				(*(stateq_out+x+y*xlen+qminus*xylen))++;
			}
			else if (q>0 && *(height+a)==*(height+x+y*xlen+qminus*xylen)-1)
			{
				(*(stateq_out+a))--;
				(*(stateq_in+x+y*xlen+qminus*xylen))--;
			}
			if (q<qlen-1 && *(height+a)==*(height+x+y*xlen+qplus*xylen))
			{
				(*(stateq_in+a))++;
				(*(stateq_out+x+y*xlen+qplus*xylen))++;
			}
			else if (q<qlen-1 && *(height+a)==*(height+x+y*xlen+qplus*xylen)-1)
			{
				(*(stateq_out+a))--;
				(*(stateq_in+x+y*xlen+qplus*xylen))--;
			}

			// Increase the selected height.
			(*(height+a))++;

			// Save info on the spin that flipped.
			parameters->coordinate=a;
			parameters->move=2;

			// If the flipped spin became active, enable it.
			if (*(map_in+a)==0 && *(statex_in+a)>0 && *(statey_in+a)>0 && *(stateq_in+a)>0)
			{
				(*index_in)++;
				*(index_in+*index_in)=a;
				*(map_in+a)=*index_in;
			}
			// If the flipped spin became inactive, disable it.
			if (*(map_out+a)!=0 && (*(statex_out+a)==0 || *(statey_out+a)==0 || *(stateq_out+a)==0))
			{
				*(index_out+j)=0;
				holes_out[holes_out_count++]=j;
				*(map_out+a)=0;
			}

			// If any of the neighboring spins became active, enable them.
			if (x>0 && *(map_out+xminus+y*xlen+q*xylen)==0 && *(statex_out+xminus+y*xlen+q*xylen)>0 && *(statey_out+xminus+y*xlen+q*xylen)>0 && *(stateq_out+xminus+y*xlen+q*xylen)>0)
			{
				(*index_out)++;
				*(index_out+*index_out)=xminus+y*xlen+q*xylen;
				*(map_out+xminus+y*xlen+q*xylen)=*index_out;
			}
			if (x<xlen-1 && *(map_out+xplus+y*xlen+q*xylen)==0 && *(statex_out+xplus+y*xlen+q*xylen)>0 && *(statey_out+xplus+y*xlen+q*xylen)>0 && *(stateq_out+xplus+y*xlen+q*xylen)>0)
			{
				(*index_out)++;
				*(index_out+*index_out)=xplus+y*xlen+q*xylen;
				*(map_out+xplus+y*xlen+q*xylen)=*index_out;
			}
			if (y>0 && *(map_out+x+yminus*xlen+q*xylen)==0 && *(statex_out+x+yminus*xlen+q*xylen)>0 && *(statey_out+x+yminus*xlen+q*xylen)>0 && *(stateq_out+x+yminus*xlen+q*xylen)>0)
			{
				(*index_out)++;
				*(index_out+*index_out)=x+yminus*xlen+q*xylen;
				*(map_out+x+yminus*xlen+q*xylen)=*index_out;
			}
			if (y<ylen-1 && *(map_out+x+yplus*xlen+q*xylen)==0 && *(statex_out+x+yplus*xlen+q*xylen)>0 && *(statey_out+x+yplus*xlen+q*xylen)>0 && *(stateq_out+x+yplus*xlen+q*xylen)>0)
			{
				(*index_out)++;
				*(index_out+*index_out)=x+yplus*xlen+q*xylen;
				*(map_out+x+yplus*xlen+q*xylen)=*index_out;
			}
			if (q>0 && *(map_out+x+y*xlen+qminus*xylen)==0 && *(statex_out+x+y*xlen+qminus*xylen)>0 && *(statey_out+x+y*xlen+qminus*xylen)>0 && *(stateq_out+x+y*xlen+qminus*xylen)>0)
			{
				(*index_out)++;
				*(index_out+*index_out)=x+y*xlen+qminus*xylen;
				*(map_out+x+y*xlen+qminus*xylen)=*index_out;
			}
			if (q<qlen-1 && *(map_out+x+y*xlen+qplus*xylen)==0 && *(statex_out+x+y*xlen+qplus*xylen)>0 && *(statey_out+x+y*xlen+qplus*xylen)>0 && *(stateq_out+x+y*xlen+qplus*xylen)>0)
			{
				(*index_out)++;
				*(index_out+*index_out)=x+y*xlen+qplus*xylen;
				*(map_out+x+y*xlen+qplus*xylen)=*index_out;
			}

			// If any of the neighboring spins became inactive, disable them.
			if (x>0 && *(map_in+xminus+y*xlen+q*xylen)!=0 && (*(statex_in+xminus+y*xlen+q*xylen)==0 || *(statey_in+xminus+y*xlen+q*xylen)==0 || *(stateq_in+xminus+y*xlen+q*xylen)==0))
			{
				*(index_in+*(map_in+xminus+y*xlen+q*xylen))=0;
				holes_in[holes_in_count++]=*(map_in+xminus+y*xlen+q*xylen);
				*(map_in+xminus+y*xlen+q*xylen)=0;
			}
			if (x<xlen-1 && *(map_in+xplus+y*xlen+q*xylen)!=0 && (*(statex_in+xplus+y*xlen+q*xylen)==0 || *(statey_in+xplus+y*xlen+q*xylen)==0 || *(stateq_in+xplus+y*xlen+q*xylen)==0))
			{
				*(index_in+*(map_in+xplus+y*xlen+q*xylen))=0;
				holes_in[holes_in_count++]=*(map_in+xplus+y*xlen+q*xylen);
				*(map_in+xplus+y*xlen+q*xylen)=0;
			}
			if (y>0 && *(map_in+x+yminus*xlen+q*xylen)!=0 && (*(statex_in+x+yminus*xlen+q*xylen)==0 || *(statey_in+x+yminus*xlen+q*xylen)==0 || *(stateq_in+x+yminus*xlen+q*xylen)==0))
			{
				*(index_in+*(map_in+x+yminus*xlen+q*xylen))=0;
				holes_in[holes_in_count++]=*(map_in+x+yminus*xlen+q*xylen);
				*(map_in+x+yminus*xlen+q*xylen)=0;
			}
			if (y<ylen-1 && *(map_in+x+yplus*xlen+q*xylen)!=0 && (*(statex_in+x+yplus*xlen+q*xylen)==0 || *(statey_in+x+yplus*xlen+q*xylen)==0 || *(stateq_in+x+yplus*xlen+q*xylen)==0))
			{
				*(index_in+*(map_in+x+yplus*xlen+q*xylen))=0;
				holes_in[holes_in_count++]=*(map_in+x+yplus*xlen+q*xylen);
				*(map_in+x+yplus*xlen+q*xylen)=0;
			}
			if (q>0 && *(map_in+x+y*xlen+qminus*xylen)!=0 && (*(statex_in+x+y*xlen+qminus*xylen)==0 || *(statey_in+x+y*xlen+qminus*xylen)==0 || *(stateq_in+x+y*xlen+qminus*xylen)==0))
			{
				*(index_in+*(map_in+x+y*xlen+qminus*xylen))=0;
				holes_in[holes_in_count++]=*(map_in+x+y*xlen+qminus*xylen);
				*(map_in+x+y*xlen+qminus*xylen)=0;
			}
			if (q<qlen-1 && *(map_in+x+y*xlen+qplus*xylen)!=0 && (*(statex_in+x+y*xlen+qplus*xylen)==0 || *(statey_in+x+y*xlen+qplus*xylen)==0 || *(stateq_in+x+y*xlen+qplus*xylen)==0))
			{
				*(index_in+*(map_in+x+y*xlen+qplus*xylen))=0;
				holes_in[holes_in_count++]=*(map_in+x+y*xlen+qplus*xylen);
				*(map_in+x+y*xlen+qplus*xylen)=0;
			}
		}
		else
		{
			rng_struct->rng_next(rng_struct);
			random_number=(rng_struct->current_double);

			j=1+(int)((*index_in)*random_number);
			
			a=*(index_in+j);

			x=a%xlen;
			y=(a/xlen)%ylen;
			q=a/xylen;

			// Determine the coordinates of the neighboring spins, accounting for the boundary conditions.
			if (x==0) xminus=xlen-1;
			else xminus=x-1;
			if (x==xlen-1) xplus=0;
			else xplus=x+1;
			if (y==0) yminus=ylen-1;
			else yminus=y-1;
			if (y==ylen-1) yplus=0;
			else yplus=y+1;
			if (q==0) qminus=qlen-1;
			else qminus=q-1;
			if (q==qlen-1) qplus=0;
			else qplus=q+1;

			// Update the state arrays.
			if (x>0 && *(height+a)==*(height+xminus+y*xlen+q*xylen))
			{
				(*(statex_out+a))++;
				(*(statex_in+xminus+y*xlen+q*xylen))++;
			}
			else if (x>0 && *(height+a)==*(height+xminus+y*xlen+q*xylen)+1)
			{
				(*(statex_in+a))--;
				(*(statex_out+xminus+y*xlen+q*xylen))--;
			}
			if (x<xlen-1 && *(height+a)==*(height+xplus+y*xlen+q*xylen))
			{
				(*(statex_out+a))++;
				(*(statex_in+xplus+y*xlen+q*xylen))++;
			}
			else if (x<xlen-1 && *(height+a)==*(height+xplus+y*xlen+q*xylen)+1)
			{
				(*(statex_in+a))--;
				(*(statex_out+xplus+y*xlen+q*xylen))--;
			}
			if (y>0 && *(height+a)==*(height+x+yminus*xlen+q*xylen))
			{
				(*(statey_out+a))++;
				(*(statey_in+x+yminus*xlen+q*xylen))++;
			}
			else if (y>0 && *(height+a)==*(height+x+yminus*xlen+q*xylen)+1)
			{
				(*(statey_in+a))--;
				(*(statey_out+x+yminus*xlen+q*xylen))--;
			}
			if (y<ylen-1 && *(height+a)==*(height+x+yplus*xlen+q*xylen))
			{
				(*(statey_out+a))++;
				(*(statey_in+x+yplus*xlen+q*xylen))++;
			}
			else if (y<ylen-1 && *(height+a)==*(height+x+yplus*xlen+q*xylen)+1)
			{
				(*(statey_in+a))--;
				(*(statey_out+x+yplus*xlen+q*xylen))--;
			}
			if (q>0 && *(height+a)==*(height+x+y*xlen+qminus*xylen))
			{
				(*(stateq_out+a))++;
				(*(stateq_in+x+y*xlen+qminus*xylen))++;
			}
			else if (q>0 && *(height+a)==*(height+x+y*xlen+qminus*xylen)+1)
			{
				(*(stateq_in+a))--;
				(*(stateq_out+x+y*xlen+qminus*xylen))--;
			}
			if (q<qlen-1 && *(height+a)==*(height+x+y*xlen+qplus*xylen))
			{
				(*(stateq_out+a))++;
				(*(stateq_in+x+y*xlen+qplus*xylen))++;
			}
			else if (q<qlen-1 && *(height+a)==*(height+x+y*xlen+qplus*xylen)+1)
			{
				(*(stateq_in+a))--;
				(*(stateq_out+x+y*xlen+qplus*xylen))--;
			}

			// Decrease the selected height.
			(*(height+a))--;

			// Save info on the spin that flipped.
			parameters->coordinate=a;
			parameters->move=1;

			// If the flipped spin became active, enable it.
			if (*(map_out+a)==0 && *(statex_out+a)>0 && *(statey_out+a)>0 && *(stateq_out+a)>0)
			{
				(*index_out)++;
				*(index_out+*index_out)=a;
				*(map_out+a)=*index_out;
			}
			// If the flipped spin became inactive, disable it.
			if (*(map_in+a)!=0 && (*(statex_in+a)==0 || *(statey_in+a)==0 || *(stateq_in+a)==0))
			{
				*(index_in+j)=0;
				holes_in[holes_in_count++]=j;
				*(map_in+a)=0;
			}

			// If any of the neighboring spins became active, enable them.
			if (x>0 && *(map_in+xminus+y*xlen+q*xylen)==0 && *(statex_in+xminus+y*xlen+q*xylen)>0 && *(statey_in+xminus+y*xlen+q*xylen)>0 && *(stateq_in+xminus+y*xlen+q*xylen)>0)
			{
				(*index_in)++;
				*(index_in+*index_in)=xminus+y*xlen+q*xylen;
				*(map_in+xminus+y*xlen+q*xylen)=*index_in;
			}
			if (x<xlen-1 && *(map_in+xplus+y*xlen+q*xylen)==0 && *(statex_in+xplus+y*xlen+q*xylen)>0 && *(statey_in+xplus+y*xlen+q*xylen)>0 && *(stateq_in+xplus+y*xlen+q*xylen)>0)
			{
				(*index_in)++;
				*(index_in+*index_in)=xplus+y*xlen+q*xylen;
				*(map_in+xplus+y*xlen+q*xylen)=*index_in;
			}
			if (y>0 && *(map_in+x+yminus*xlen+q*xylen)==0 && *(statex_in+x+yminus*xlen+q*xylen)>0 && *(statey_in+x+yminus*xlen+q*xylen)>0 && *(stateq_in+x+yminus*xlen+q*xylen)>0)
			{
				(*index_in)++;
				*(index_in+*index_in)=x+yminus*xlen+q*xylen;
				*(map_in+x+yminus*xlen+q*xylen)=*index_in;
			}
			if (y<ylen-1 && *(map_in+x+yplus*xlen+q*xylen)==0 && *(statex_in+x+yplus*xlen+q*xylen)>0 && *(statey_in+x+yplus*xlen+q*xylen)>0 && *(stateq_in+x+yplus*xlen+q*xylen)>0)
			{
				(*index_in)++;
				*(index_in+*index_in)=x+yplus*xlen+q*xylen;
				*(map_in+x+yplus*xlen+q*xylen)=*index_in;
			}
			if (q>0 && *(map_in+x+y*xlen+qminus*xylen)==0 && *(statex_in+x+y*xlen+qminus*xylen)>0 && *(statey_in+x+y*xlen+qminus*xylen)>0 && *(stateq_in+x+y*xlen+qminus*xylen)>0)
			{
				(*index_in)++;
				*(index_in+*index_in)=x+y*xlen+qminus*xylen;
				*(map_in+x+y*xlen+qminus*xylen)=*index_in;
			}
			if (q<qlen-1 && *(map_in+x+y*xlen+qplus*xylen)==0 && *(statex_in+x+y*xlen+qplus*xylen)>0 && *(statey_in+x+y*xlen+qplus*xylen)>0 && *(stateq_in+x+y*xlen+qplus*xylen)>0)
			{
				(*index_in)++;
				*(index_in+*index_in)=x+y*xlen+qplus*xylen;
				*(map_in+x+y*xlen+qplus*xylen)=*index_in;
			}

			// If any of the neighboring spins became inactive, disable them.
			if (x>0 && *(map_out+xminus+y*xlen+q*xylen)!=0 && (*(statex_out+xminus+y*xlen+q*xylen)==0 || *(statey_out+xminus+y*xlen+q*xylen)==0 || *(stateq_out+xminus+y*xlen+q*xylen)==0))
			{
				*(index_out+*(map_out+xminus+y*xlen+q*xylen))=0;
				holes_out[holes_out_count++]=*(map_out+xminus+y*xlen+q*xylen);
				*(map_out+xminus+y*xlen+q*xylen)=0;
			}
			if (x<xlen-1 && *(map_out+xplus+y*xlen+q*xylen)!=0 && (*(statex_out+xplus+y*xlen+q*xylen)==0 || *(statey_out+xplus+y*xlen+q*xylen)==0 || *(stateq_out+xplus+y*xlen+q*xylen)==0))
			{
				*(index_out+*(map_out+xplus+y*xlen+q*xylen))=0;
				holes_out[holes_out_count++]=*(map_out+xplus+y*xlen+q*xylen);
				*(map_out+xplus+y*xlen+q*xylen)=0;
			}
			if (y>0 && *(map_out+x+yminus*xlen+q*xylen)!=0 && (*(statex_out+x+yminus*xlen+q*xylen)==0 || *(statey_out+x+yminus*xlen+q*xylen)==0 || *(stateq_out+x+yminus*xlen+q*xylen)==0))
			{
				*(index_out+*(map_out+x+yminus*xlen+q*xylen))=0;
				holes_out[holes_out_count++]=*(map_out+x+yminus*xlen+q*xylen);
				*(map_out+x+yminus*xlen+q*xylen)=0;
			}
			if (y<ylen-1 && *(map_out+x+yplus*xlen+q*xylen)!=0 && (*(statex_out+x+yplus*xlen+q*xylen)==0 || *(statey_out+x+yplus*xlen+q*xylen)==0 || *(stateq_out+x+yplus*xlen+q*xylen)==0))
			{
				*(index_out+*(map_out+x+yplus*xlen+q*xylen))=0;
				holes_out[holes_out_count++]=*(map_out+x+yplus*xlen+q*xylen);
				*(map_out+x+yplus*xlen+q*xylen)=0;
			}
			if (q>0 && *(map_out+x+y*xlen+qminus*xylen)!=0 && (*(statex_out+x+y*xlen+qminus*xylen)==0 || *(statey_out+x+y*xlen+qminus*xylen)==0 || *(stateq_out+x+y*xlen+qminus*xylen)==0))
			{
				*(index_out+*(map_out+x+y*xlen+qminus*xylen))=0;
				holes_out[holes_out_count++]=*(map_out+x+y*xlen+qminus*xylen);
				*(map_out+x+y*xlen+qminus*xylen)=0;
			}
			if (q<qlen-1 && *(map_out+x+y*xlen+qplus*xylen)!=0 && (*(statex_out+x+y*xlen+qplus*xylen)==0 || *(statey_out+x+y*xlen+qplus*xylen)==0 || *(stateq_out+x+y*xlen+qplus*xylen)==0))
			{
				*(index_out+*(map_out+x+y*xlen+qplus*xylen))=0;
				holes_out[holes_out_count++]=*(map_out+x+y*xlen+qplus*xylen);
				*(map_out+x+y*xlen+qplus*xylen)=0;
			}
		}

		// Fill in holes in the active spins array for heights that can increase, if necessary.		
		holes_out_count--;
		while (holes_out_count>=0)
		{
			if (*(index_out+*index_out)!=0 || (*(index_out+*index_out)==0 && *map_out==*index_out))
			{
				*(index_out+holes_out[holes_out_count])=*(index_out+*index_out);
				*(map_out+*(index_out+*index_out))=holes_out[holes_out_count];
				*(index_out+*index_out)=0;
				holes_out[holes_out_count]=0;
			}
			else
			{
				for (a=0; a<6; a++)
				{
					if (holes_out[a]==*index_out)
					{
						for (b=a; b<6; b++)
						{
							holes_out[b]=holes_out[b+1];
						}
						break;
					}
				}
			}
			
			(*index_out)--;
			holes_out_count--;

			if (*index_out==0) break;
		}
		holes_out_count=0;

		// Fill in holes in the active spins array for heights that can decrease, if necessary.		
		holes_in_count--;
		while (holes_in_count>=0)
		{
			if (*(index_in+*index_in)!=0 || (*(index_in+*index_in)==0 && *map_in==*index_in))
			{
				*(index_in+holes_in[holes_in_count])=*(index_in+*index_in);
				*(map_in+*(index_in+*index_in))=holes_in[holes_in_count];
				*(index_in+*index_in)=0;
				holes_in[holes_in_count]=0;
			}
			else
			{
				for (a=0; a<6; a++)
				{
					if (holes_in[a]==*index_in)
					{
						for (b=a; b<6; b++)
						{
							holes_in[b]=holes_in[b+1];
						}
						break;
					}
				}
			}
			
			(*index_in)--;
			holes_in_count--;

			if (*index_in==0) break;
		}
		holes_in_count=0;
	
		// Do intermediate processing.
		if (step!=0)
		{
			while (step[step_index]!=0 && step_index<step_size)
			{
				result=step[step_index++](command_run, 0, data, data_parameters, data_size, parameters);
				if (result==result_error) return result_error;
				else if (result==result_done) {evolve_continue=0; break;}
			}
			step_index=0;
		}

		parameters->move=0;
	}
	while (evolve_continue==1 &&
		((parameters->steps>0 && parameters->steps<parameters->maxsteps) ||
		(parameters->time>0 && parameters->time<parameters->maxtime)));
	//
	// The simulation stops if:
	// 	- the # of active spins is zero,
	// 	- the number of steps exceeds the maximum allowed number of steps, or
	// 	- the time exceeds the maximum allowed time.

	// Send 'end' to all functions in 'step'.
	if (step!=0)
	{
		while (step[step_index]!=0 && step_index<step_size)
		{
			if (step[step_index++](command_end, 0, data, data_parameters, data_size, parameters)==result_error) return result_error;
		}
		step_index=0;
	}

	return 0;
}

