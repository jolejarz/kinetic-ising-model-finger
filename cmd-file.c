/**************************************************************
***************************************************************
*** 
***   cmd-file.c
***
***   Jason Olejarz
***   2011-02-15
***
***   This file contains commands for file I/O.
***
***************************************************************
**************************************************************/

void cmd_load2d()
{
	short int data_index=arg_short_int[0];

	unsigned long int size;

	struct run2d_parameters *parameters;
	int *parameters_size;
	
	if (data_input(data, data_parameters, &parameters, &parameters_size, data_index, data_num)==1) return;

	FILE *datafile=fopen(arg_string[0], "r");
	
	fseek (datafile, 0, SEEK_END);
	size=ftell (datafile);
	rewind (datafile);

	int xlen=parameters->xlen;
	int x;
	int current;

	int *height=parameters->height;
	int *state_out=parameters->state_out;
	int *state_in=parameters->state_in;
	int *map_out=parameters->map_out;
	int *index_out=parameters->index_out;
	int *map_in=parameters->map_in;
	int *index_in=parameters->index_in;

	// Reset all arrays.
	memset(height, 0, sizeof(int)*xlen);
	memset(state_out, 0, sizeof(int)*xlen);
	memset(state_in, 0, sizeof(int)*xlen);
	memset(map_out, 0, sizeof(int)*xlen);
	memset(index_out, 0, sizeof(int)*(1+xlen));
	memset(map_in, 0, sizeof(int)*xlen);
	memset(index_in, 0, sizeof(int)*(1+xlen));
	
	//fread (&((parameters->rng_struct)->current_long_int), 1, sizeof(unsigned long int), datafile);
	//((parameters->rng_struct)->rng_seed)(parameters->rng_struct, ((parameters->rng_struct)->current_long_int));
	//
	// The state of the RNG is not saved by `save2d'.  If the state of the RNG was saved, then
	// the map and index arrays should also be saved.  This would require a lot of disk space.
	//
	fread (&(parameters->steps), 1, sizeof(unsigned long int), datafile);
	fread (&(parameters->time), 1, sizeof(double), datafile);

	for (x=0; x<xlen; x++)
	{
		fread(height+x, 1, sizeof(int), datafile);

		if (*(height+x)==0) break;
	}

	// Set up the state, map, and index arrays.
	for (x=0; x<xlen; x++)
	{
		current=*(height+x);
		
		if (x==0)
		{
			*(state_out+x)=1;

			(*index_out)++;
			*(index_out+*index_out)=x;
			*(map_out+x)=*index_out;

			if (*(height+(x+1))<current)
			{
				*(state_in+x)=1;

				(*index_in)++;
				*(index_in+*index_in)=x;
				*(map_in+x)=*index_in;
			}
		}
		else if (x==xlen-1)
		{
			*(state_out+x)=1;

			(*index_out)++;
			*(index_out+*index_out)=x;
			*(map_out+x)=*index_out;

			if (*(height+(x-1))<current)
			{
				*(state_in+x)=1;

				(*index_in)++;
				*(index_in+*index_in)=x;
				*(map_in+x)=*index_in;
			}
		}
		else
		{
			if (*(height+(x-1))>current || *(height+(x+1))>current)
			{
				*(state_out+x)=1;

				(*index_out)++;
				*(index_out+*index_out)=x;
				*(map_out+x)=*index_out;
			}

			if (*(height+(x-1))<current || *(height+(x+1))<current)
			{
				*(state_in+x)=1;

				(*index_in)++;
				*(index_in+*index_in)=x;
				*(map_in+x)=*index_in;
			}
		}
	}

	fclose(datafile);
	
	return;
}

void cmd_load2dnnn()
{
	short int data_index=arg_short_int[0];

	unsigned long int size;

	struct run2d_parameters *parameters;
	int *parameters_size;
	
	if (data_input(data, data_parameters, &parameters, &parameters_size, data_index, data_num)==1) return;

	FILE *datafile=fopen(arg_string[0], "r");
	
	fseek (datafile, 0, SEEK_END);
	size=ftell (datafile);
	rewind (datafile);

	int xlen=parameters->xlen;
	int x;

	int *height=parameters->height;
	int *state_minus=parameters->state_minus;
	int *state_plus=parameters->state_plus;
	int *map_out=parameters->map_out;
	int *index_out=parameters->index_out;
	int *map_in=parameters->map_in;
	int *index_in=parameters->index_in;
	int *map_out_2=parameters->map_out_2;
	int *index_out_2=parameters->index_out_2;
	int *map_in_2=parameters->map_in_2;
	int *index_in_2=parameters->index_in_2;

	// Reset all arrays.
	memset(height, 0, sizeof(int)*xlen);
	memset(state_minus, 0, sizeof(int)*xlen);
	memset(state_plus, 0, sizeof(int)*xlen);
	memset(map_out, 0, sizeof(int)*xlen);
	memset(index_out, 0, sizeof(int)*(1+xlen));
	memset(map_in, 0, sizeof(int)*xlen);
	memset(index_in, 0, sizeof(int)*(1+xlen));
	memset(map_out_2, 0, sizeof(int)*xlen);
	memset(index_out_2, 0, sizeof(int)*(1+xlen));
	memset(map_in_2, 0, sizeof(int)*xlen);
	memset(index_in_2, 0, sizeof(int)*(1+xlen));
	
	//fread (&((parameters->rng_struct)->current_long_int), 1, sizeof(unsigned long int), datafile);
	//((parameters->rng_struct)->rng_seed)(parameters->rng_struct, ((parameters->rng_struct)->current_long_int));
	//
	// The state of the RNG is not saved by `save2d'.  If the state of the RNG was saved, then
	// the map and index arrays should also be saved.  This would require a lot of disk space.
	//
	fread (&(parameters->steps), 1, sizeof(unsigned long int), datafile);
	fread (&(parameters->time), 1, sizeof(double), datafile);

	for (x=0; x<xlen; x++)
	{
		fread(height+x, 1, sizeof(int), datafile);

		if (*(height+x)==0) break;
	}

	// Set up the state arrays.
	*state_minus=2;
	*state_plus=*(height+(x+1))-*(height+x);
	*(state_minus+xlen-1)=*(height+(x-1))-*(height+x);
	*(state_plus+xlen-1)=2;
	for (x=1; x<xlen-1; x++)
	{
		*(state_minus+x)=*(height+(x-1))-*(height+x);
		*(state_plus+x)=*(height+(x+1))-*(height+x);
	}

	// Set up the map and index arrays.
	for (x=0; x<xlen; x++)
	{
		if ((*(state_minus+x)>1 && *(state_plus+x)<0) || (*(state_minus+x)<0 && *(state_plus+x)>1) || (*(state_minus+x)==1 && *(state_plus+x)==0) || (*(state_minus+x)==0 && *(state_plus+x)==1))
		{
			(*index_out)++;
			*(index_out+*index_out)=x;
			*(map_out+x)=*index_out;
		}
		if ((*(state_minus+x)>0 && *(state_plus+x)<-1) || (*(state_minus+x)<-1 && *(state_plus+x)>0) || (*(state_minus+x)==0 && *(state_plus+x)==-1) || (*(state_minus+x)==-1 && *(state_plus+x)==0))
		{
			(*index_in)++;
			*(index_in+*index_in)=x;
			*(map_in+x)=*index_in;
		}
		if ((*(state_minus+x)>1 && *(state_plus+x)==0) || (*(state_minus+x)==0 && *(state_plus+x)>1) || (*(state_minus+x)>0 && *(state_plus+x)>0))
		{
			(*index_out_2)++;
			*(index_out_2+*index_out_2)=x;
			*(map_out_2+x)=*index_out_2;
		}
		if ((*(state_minus+x)==0 && *(state_plus+x)<-1) || (*(state_minus+x)<-1 && *(state_plus+x)==0))
		{
			(*index_in_2)++;
			*(index_in_2+*index_in_2)=x;
			*(map_in_2+x)=*index_in_2;
		}
	}

	fclose(datafile);
	
	return;
}

void cmd_load3d()
{
	short int data_index=arg_short_int[0];
	int size=arg_int[0];
	
	struct run_parameters *p;
	int *p_size;

	if (data_input(data, data_parameters, &p, &p_size, data_index, data_num)==1) return result_error;

	FILE *datafile=fopen(arg_string[0], "r");
		
	size=fread(p->height, 1, size, datafile);

	fclose(datafile);
	
	printf("%d bytes were read from %s.\n", size, arg_string[0]);

	return;
}

void cmd_load3davg()
{
	short int data_index=arg_short_int[0];
	int size=arg_int[0];
	
	struct run_parameters *p;
	int *p_size;

	if (data_input(data, data_parameters, &p, &p_size, data_index, data_num)==1) return result_error;

	FILE *datafile=fopen(arg_string[0], "r");
		
	size=fread(p->average_height, 1, size, datafile);

	fclose(datafile);
	
	printf("%d bytes were read from %s.\n", size, arg_string[0]);

	return;
}

void cmd_save()
{
	short int data_index=arg_short_int[0];

	void *input;
	int *input_size;
	
	if (data_input(data, data_parameters, &input, &input_size, data_index, data_num)==1) return;

	FILE *datafile=fopen(arg_string[0], "w");
		
	fwrite(input, 1, *input_size, datafile);
	
	fclose(datafile);
	
	printf("%d bytes were written to %s.\n", *input_size, arg_string[0]);
	
	return;
}

void cmd_save2d()
{
	short int data_index=arg_short_int[0];

	struct run2d_parameters *parameters;
	int *parameters_size;
	
	if (data_input(data, data_parameters, &parameters, &parameters_size, data_index, data_num)==1) return;

	FILE *datafile=fopen(arg_string[0], "w");

	//fwrite(&((parameters->rng_struct)->current_long_int), 1, sizeof(unsigned long int), datafile);
	//
	// The state of the RNG is not saved by `save2d'.  If the state of the RNG was saved, then
	// the map and index arrays should also be saved.  This would require a lot of disk space.
	//
	fwrite(&(parameters->steps), 1, sizeof(unsigned long int), datafile);
	fwrite(&(parameters->time), 1, sizeof(double), datafile);
	
	int x;
	int xlen=parameters->xlen;

	for (x=0; x<xlen; x++)
	{
		fwrite(parameters->height+x, 1, sizeof(int), datafile);
		
		if (*(parameters->height+x)==0) break;
	}
	
	fclose(datafile);
	
	return;
}

void cmd_save3d()
{
	short int data_index=arg_short_int[0];

	struct run_parameters *p;
	int *p_size;

	if (data_input(data, data_parameters, &p, &p_size, data_index, data_num)==1) return result_error;

	FILE *datafile=fopen(arg_string[0], "w");
		
	fwrite(p->height, 1, sizeof(int)*(p->xlen)*(p->ylen), datafile);
	
	fclose(datafile);
	
	printf("%d bytes were written to %s.\n", sizeof(int)*(p->xlen)*(p->ylen), arg_string[0]);
	
	return;
}

void cmd_save3davg()
{
	short int data_index=arg_short_int[0];

	struct run_parameters *p;
	int *p_size;

	if (data_input(data, data_parameters, &p, &p_size, data_index, data_num)==1) return result_error;

	FILE *datafile=fopen(arg_string[0], "w");
		
	fwrite(p->average_height, 1, sizeof(double)*(p->xlen)*(p->ylen), datafile);
	
	fclose(datafile);
	
	printf("%d bytes were written to %s.\n", sizeof(double)*(p->xlen)*(p->ylen), arg_string[0]);
	
	return;
}

void cmd_load4d()
{
	short int data_index=arg_short_int[0];
	int size=arg_int[0];
	
	struct run_parameters_4d *p;
	int *p_size;

	if (data_input(data, data_parameters, &p, &p_size, data_index, data_num)==1) return result_error;

	FILE *datafile=fopen(arg_string[0], "r");
		
	size=fread(p->height, 1, size, datafile);

	fclose(datafile);
	
	printf("%d bytes were read from %s.\n", size, arg_string[0]);

	return;
}

void cmd_load4davg()
{
	short int data_index=arg_short_int[0];
	int size=arg_int[0];
	
	struct run_parameters_4d *p;
	int *p_size;

	if (data_input(data, data_parameters, &p, &p_size, data_index, data_num)==1) return result_error;

	FILE *datafile=fopen(arg_string[0], "r");
		
	size=fread(p->average_height, 1, size, datafile);

	fclose(datafile);
	
	printf("%d bytes were read from %s.\n", size, arg_string[0]);

	return;
}

void cmd_save4d()
{
	short int data_index=arg_short_int[0];

	struct run_parameters_4d *p;
	int *p_size;

	if (data_input(data, data_parameters, &p, &p_size, data_index, data_num)==1) return result_error;

	FILE *datafile=fopen(arg_string[0], "w");
		
	fwrite(p->height, 1, sizeof(int)*(p->xlen)*(p->ylen)*(p->qlen), datafile);
	
	fclose(datafile);
	
	printf("%d bytes were written to %s.\n", sizeof(int)*(p->xlen)*(p->ylen)*(p->qlen), arg_string[0]);
	
	return;
}

void cmd_save4davg()
{
	short int data_index=arg_short_int[0];

	struct run_parameters_4d *p;
	int *p_size;

	if (data_input(data, data_parameters, &p, &p_size, data_index, data_num)==1) return result_error;

	FILE *datafile=fopen(arg_string[0], "w");
		
	fwrite(p->average_height, 1, sizeof(double)*(p->xlen)*(p->ylen)*(p->qlen), datafile);
	
	fclose(datafile);
	
	printf("%d bytes were written to %s.\n", sizeof(double)*(p->xlen)*(p->ylen)*(p->qlen), arg_string[0]);
	
	return;
}

void cmd_savetext()
{
	// All data in the specified data block is written in text format to the output file.
	
	short int data_index=arg_short_int[0];

	double *input;
	int *input_size;
	
	if (data_input(data, data_parameters, &input, &input_size, data_index, data_num)==1) return;

	FILE *datafile=fopen(arg_string[0], "w");
	
	int i;
	
	for (i=0; i<(*input_size)/sizeof(double); i++)
	{
		fprintf(datafile, "%lf\n", *(input+i));
	}
	
	fclose(datafile);
	
	printf("%d numbers were written to %s.\n", (*input_size)/sizeof(double), arg_string[0]);
	
	return;
}

void cmd_xy()
{
	short int data_index_x=arg_short_int[0];
	short int data_index_y=arg_short_int[1];

	if (data[data_index_x]==0)
	{
		printf("The x array is empty.\n");
		return;
	}
	if (data[data_index_y]==0)
	{
		printf("The y array is empty.\n");
		return;
	}

	double *x_data=data[data_index_x], *y_data=data[data_index_y];
	
	int *x_size=data_parameters[data_index_x], *y_size=data_parameters[data_index_y];
	if (*x_size!=*y_size)
	{
		printf("The sizes of the x and y arrays must be the same.\n");
		return;
	}
	
	int i;
	
	FILE *data=fopen(arg_string[0], "w");

	for (i=0; i<(*x_size/sizeof(double)); i++)
	{
		fprintf (data, "%lf %.12lf\n", *(x_data+i), *(y_data+i));
	}
	
	fclose(data);
	
	return;
}

