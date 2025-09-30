/**************************************************************
***************************************************************
*** 
***   cmd-set.c
***
***   Jason Olejarz
***   2011-01-26
***
***   This file contains commands for setting parameters.
***
***************************************************************
**************************************************************/

void cmd_cpcur()
{
	short int data_index=arg_short_int[0];
	
	static struct run_parameters *p;
	static int *p_size;
	
	if (data_input(data, data_parameters, &p, &p_size, data_index, data_num)==1) return result_error;
	
	memcpy (p->height_initial, p->height, sizeof(int)*(p->xlen)*(p->ylen));
	
	return;
}

void cmd_rnglcg()
{
	short int data_index=arg_short_int[0];
	
	struct rng_struct *rng_struct;
	int *rng_struct_size;
	
	// Allocate a block of memory to store info for the random number generator.
	if (data_output(data, data_parameters, &rng_struct, &rng_struct_size, sizeof(struct rng_struct), sizeof(int), data_index, data_num)==1) return result_error;
	
	rng_struct->rng_alloc=rng_alloc_lcg;
	rng_struct->rng_seed=rng_seed_lcg;
	rng_struct->rng_next=rng_next_lcg;

	rng_struct->rng_alloc(rng_struct);
	
	return;
}

void cmd_rngmt()
{
	short int data_index=arg_short_int[0];
	
	struct rng_struct *rng_struct;
	int *rng_struct_size;
	
	// Allocate a block of memory to store info for the random number generator.
	if (data_output(data, data_parameters, &rng_struct, &rng_struct_size, sizeof(struct rng_struct), sizeof(int), data_index, data_num)==1) return result_error;
	
	rng_struct->rng_alloc=rng_alloc_mt;
	rng_struct->rng_seed=rng_seed_mt;
	rng_struct->rng_next=rng_next_mt;

	rng_struct->rng_alloc(rng_struct);
	
	return;
}

void cmd_seed()
{
	set_seed(arg_double[0], arg_double[1], data[arg_short_int[0]]);
	return;
}

void cmd_set2d()
{
	short int data_index=arg_short_int[0];
	short int data_index_rng=arg_short_int[1];
	int xlen=arg_int[0];
	unsigned long int maxsteps=arg_unsigned_long_int[0];
	double maxtime=arg_double[0];
	
	static struct run2d_parameters *parameters;
	static int *parameters_size;
	
	int i, x;

	// Allocate a block of memory to store parameter values.
	if (data_output(data, data_parameters, &parameters, &parameters_size, sizeof(struct run2d_parameters), sizeof(int), data_index, data_num)==1) return result_error;

	// Fill in the parameters.
	parameters->rng_struct=data[data_index_rng];
	parameters->xlen=xlen;
	parameters->maxsteps=maxsteps;
	parameters->maxtime=maxtime;

	// Allocate memory.
	parameters->height=(int*)malloc (sizeof(int)*xlen);
	parameters->state_out=(int*)malloc (sizeof(int)*xlen);
	parameters->state_in=(int*)malloc (sizeof(int)*xlen);
	parameters->map_out=(int*)malloc (sizeof(int)*xlen);
	parameters->index_out=(int*)malloc (sizeof(int)*(1+xlen));
	parameters->map_in=(int*)malloc (sizeof(int)*xlen);
	parameters->index_in=(int*)malloc (sizeof(int)*(1+xlen));

	// Load the initial state.
	memset (parameters->height, 0, sizeof(int)*xlen);
	memset (parameters->state_out, 0, sizeof(int)*xlen);
	memset (parameters->state_in, 0, sizeof(int)*xlen);
	(*(parameters->state_out))++;
	(*(parameters->state_out+(xlen-1)))++;
	parameters->steps=0;
	parameters->time=0;

	memset(parameters->map_out, 0, sizeof(int)*xlen);
	memset(parameters->index_out, 0, sizeof(int)*(1+xlen));
	memset(parameters->map_in, 0, sizeof(int)*xlen);
	memset(parameters->index_in, 0, sizeof(int)*(1+xlen));

	// Initially, only the heights at x=0 and x=xlen-1 can increase.
	// Update the map and index arrays.

	(*(parameters->index_out))++;
	*(parameters->index_out+*(parameters->index_out))=0;
	*(parameters->map_out)=*(parameters->index_out);

	(*(parameters->index_out))++;
	*(parameters->index_out+*(parameters->index_out))=xlen-1;
	*(parameters->map_out+(xlen-1))=*(parameters->index_out);

	return;
}

void cmd_set2dnnn()
{
	short int data_index=arg_short_int[0];
	short int data_index_rng=arg_short_int[1];
	int xlen=arg_int[0];
	unsigned long int maxsteps=arg_unsigned_long_int[0];
	double maxtime=arg_double[0];
	double rate_factor=arg_double[1];
	double time_factor=arg_double[2];
	
	static struct run2d_parameters *parameters;
	static int *parameters_size;
	
	int i, x;

	// Allocate a block of memory to store parameter values.
	if (data_output(data, data_parameters, &parameters, &parameters_size, sizeof(struct run2d_parameters), sizeof(int), data_index, data_num)==1) return result_error;

	// Fill in the parameters.
	parameters->rng_struct=data[data_index_rng];
	parameters->xlen=xlen;
	parameters->maxsteps=maxsteps;
	parameters->maxtime=maxtime;
	parameters->rate_factor=rate_factor;
	parameters->time_factor=time_factor;

        // Allocate memory.
        parameters->height=(int*)malloc (sizeof(int)*xlen);
        parameters->state_minus=(int*)malloc (sizeof(int)*xlen);
        parameters->state_plus=(int*)malloc (sizeof(int)*xlen);
        parameters->map_out=(int*)malloc (sizeof(int)*xlen);
        parameters->index_out=(int*)malloc (sizeof(int)*(1+xlen));
        parameters->map_in=(int*)malloc (sizeof(int)*xlen);
        parameters->index_in=(int*)malloc (sizeof(int)*(1+xlen));
        parameters->map_out_2=(int*)malloc (sizeof(int)*xlen);
        parameters->index_out_2=(int*)malloc (sizeof(int)*(1+xlen));
        parameters->map_in_2=(int*)malloc (sizeof(int)*xlen);
        parameters->index_in_2=(int*)malloc (sizeof(int)*(1+xlen));

	// Load the initial state.
	memset (parameters->height, 0, sizeof(int)*xlen);
	memset (parameters->state_minus, 0, sizeof(int)*xlen);
	memset (parameters->state_plus, 0, sizeof(int)*xlen);
	*(parameters->state_minus)=2;
	*(parameters->state_plus+(xlen-1))=2;
	parameters->steps=0;
	parameters->time=0;
	
	memset(parameters->map_out, 0, sizeof(int)*xlen);
	memset(parameters->index_out, 0, sizeof(int)*(1+xlen));
	memset(parameters->map_in, 0, sizeof(int)*xlen);
	memset(parameters->index_in, 0, sizeof(int)*(1+xlen));
	memset(parameters->map_out_2, 0, sizeof(int)*xlen);
	memset(parameters->index_out_2, 0, sizeof(int)*(1+xlen));
	memset(parameters->map_in_2, 0, sizeof(int)*xlen);
	memset(parameters->index_in_2, 0, sizeof(int)*(1+xlen));
	
	// Initially, only the heights at x=0 and x=xlen-1 can increase.
	// Update the map and index arrays.

	(*(parameters->index_out_2))++;
	*(parameters->index_out_2+*(parameters->index_out_2))=0;
	*(parameters->map_out_2)=*(parameters->index_out_2);

	(*(parameters->index_out_2))++;
	*(parameters->index_out_2+*(parameters->index_out_2))=xlen-1;
	*(parameters->map_out_2+(xlen-1))=*(parameters->index_out_2);

	return;
}

void cmd_set3d()
{
	short int data_index=arg_short_int[0];
	short int data_index_rng=arg_short_int[1];
	int xlen=arg_int[0];
	int ylen=arg_int[1];
	unsigned long int maxsteps=arg_unsigned_long_int[0];
	double maxtime=arg_double[0];
	
	static struct run_parameters *parameters;
	static int *parameters_size;
	
	int i, x, y;

	// Allocate a block of memory to store parameter values.
	if (data_output(data, data_parameters, &parameters, &parameters_size, sizeof(struct run_parameters), sizeof(int), data_index, data_num)==1) return result_error;

	// Fill in the parameters.
	parameters->rng_struct=data[data_index_rng];
	parameters->xlen=xlen;
	parameters->ylen=ylen;
	parameters->maxsteps=maxsteps;
	parameters->maxtime=maxtime;

	// Allocate memory.
	parameters->height_initial=(int*)malloc (sizeof(int)*xlen*ylen);
	parameters->height=(int*)malloc (sizeof(int)*xlen*ylen);
	parameters->statex_out_initial=(int*)malloc (sizeof(int)*xlen*ylen);
	parameters->statex_out=(int*)malloc (sizeof(int)*xlen*ylen);
	parameters->statex_in_initial=(int*)malloc (sizeof(int)*xlen*ylen);
	parameters->statex_in=(int*)malloc (sizeof(int)*xlen*ylen);
	parameters->statey_out_initial=(int*)malloc (sizeof(int)*xlen*ylen);
	parameters->statey_out=(int*)malloc (sizeof(int)*xlen*ylen);
	parameters->statey_in_initial=(int*)malloc (sizeof(int)*xlen*ylen);
	parameters->statey_in=(int*)malloc (sizeof(int)*xlen*ylen);
	parameters->map_out=(int*)malloc (sizeof(int)*xlen*ylen);
	parameters->index_out=(int*)malloc (sizeof(int)*(1+xlen*ylen));
	parameters->map_in=(int*)malloc (sizeof(int)*xlen*ylen);
	parameters->index_in=(int*)malloc (sizeof(int)*(1+xlen*ylen));
	parameters->average_height=(double*)malloc (sizeof(double)*xlen*ylen);

	// Load the initial state.
	memset (parameters->height_initial, 0, sizeof(int)*xlen*ylen);
	memset (parameters->statex_out_initial, 0, sizeof(int)*xlen*ylen);
	memset (parameters->statex_in_initial, 0, sizeof(int)*xlen*ylen);
	memset (parameters->statey_out_initial, 0, sizeof(int)*xlen*ylen);
	memset (parameters->statey_in_initial, 0, sizeof(int)*xlen*ylen);
	
	// Set the states of the boundary spins.
	for (i=0; i<xlen; i++)
	{
		(*(parameters->statey_out_initial+i))++;
	}
	for (i=(ylen-1)*xlen; i<(ylen-1)*xlen+xlen; i++)
	{
		(*(parameters->statey_out_initial+i))++;
	}
	for (i=0; i<ylen*xlen; i+=xlen)
	{
		(*(parameters->statex_out_initial+i))++;
	}
	for (i=xlen-1; i<ylen*xlen; i+=xlen)
	{
		(*(parameters->statex_out_initial+i))++;
	}

	return;
}

void cmd_set4d()
{
	short int data_index=arg_short_int[0];
	short int data_index_rng=arg_short_int[1];
	int xlen=arg_int[0];
	int ylen=arg_int[1];
	int qlen=arg_int[2];
	unsigned long int maxsteps=arg_unsigned_long_int[0];
	double maxtime=arg_double[0];
	
	static struct run_parameters_4d *parameters;
	static int *parameters_size;
	
	int i, x, y, q;

	// Allocate a block of memory to store parameter values.
	if (data_output(data, data_parameters, &parameters, &parameters_size, sizeof(struct run_parameters_4d), sizeof(int), data_index, data_num)==1) return result_error;

	// Fill in the parameters.
	parameters->rng_struct=data[data_index_rng];
	parameters->xlen=xlen;
	parameters->ylen=ylen;
	parameters->qlen=qlen;
	parameters->maxsteps=maxsteps;
	parameters->maxtime=maxtime;

	// Allocate memory.
	parameters->height_initial=(int*)malloc (sizeof(int)*xlen*ylen*qlen);
	parameters->height=(int*)malloc (sizeof(int)*xlen*ylen*qlen);
	parameters->statex_out_initial=(int*)malloc (sizeof(int)*xlen*ylen*qlen);
	parameters->statex_out=(int*)malloc (sizeof(int)*xlen*ylen*qlen);
	parameters->statex_in_initial=(int*)malloc (sizeof(int)*xlen*ylen*qlen);
	parameters->statex_in=(int*)malloc (sizeof(int)*xlen*ylen*qlen);
	parameters->statey_out_initial=(int*)malloc (sizeof(int)*xlen*ylen*qlen);
	parameters->statey_out=(int*)malloc (sizeof(int)*xlen*ylen*qlen);
	parameters->statey_in_initial=(int*)malloc (sizeof(int)*xlen*ylen*qlen);
	parameters->statey_in=(int*)malloc (sizeof(int)*xlen*ylen*qlen);
	parameters->stateq_out_initial=(int*)malloc (sizeof(int)*xlen*ylen*qlen);
	parameters->stateq_out=(int*)malloc (sizeof(int)*xlen*ylen*qlen);
	parameters->stateq_in_initial=(int*)malloc (sizeof(int)*xlen*ylen*qlen);
	parameters->stateq_in=(int*)malloc (sizeof(int)*xlen*ylen*qlen);
	parameters->map_out=(int*)malloc (sizeof(int)*xlen*ylen*qlen);
	parameters->index_out=(int*)malloc (sizeof(int)*(1+xlen*ylen*qlen));
	parameters->map_in=(int*)malloc (sizeof(int)*xlen*ylen*qlen);
	parameters->index_in=(int*)malloc (sizeof(int)*(1+xlen*ylen*qlen));
	parameters->average_height=(double*)malloc (sizeof(double)*xlen*ylen*qlen);

	// Load the initial state.
	memset (parameters->height_initial, 0, sizeof(int)*xlen*ylen*qlen);
	memset (parameters->statex_out_initial, 0, sizeof(int)*xlen*ylen*qlen);
	memset (parameters->statex_in_initial, 0, sizeof(int)*xlen*ylen*qlen);
	memset (parameters->statey_out_initial, 0, sizeof(int)*xlen*ylen*qlen);
	memset (parameters->statey_in_initial, 0, sizeof(int)*xlen*ylen*qlen);
	memset (parameters->stateq_out_initial, 0, sizeof(int)*xlen*ylen*qlen);
	memset (parameters->stateq_in_initial, 0, sizeof(int)*xlen*ylen*qlen);

	// Set the states of the boundary spins.
	for (q=0; q<qlen; q++)
	{
		for (y=0; y<ylen; y++)
		{
			for (x=0; x<xlen; x++)
			{
				if (x==0 || x==xlen-1) (*(parameters->statex_out_initial+x+y*xlen+q*xlen*ylen))++;
				if (y==0 || y==ylen-1) (*(parameters->statey_out_initial+x+y*xlen+q*xlen*ylen))++;
				if (q==0 || q==qlen-1) (*(parameters->stateq_out_initial+x+y*xlen+q*xlen*ylen))++;
			}
		}
	}

	return;
}

void cmd_settsc()
{
	set_settsc(data[arg_short_int[0]]);
	return;
}

