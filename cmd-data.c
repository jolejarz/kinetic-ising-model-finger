/**************************************************************
***************************************************************
*** 
***   cmd-data.c
***
***   Jason Olejarz
***   2011-01-26
***
***   This file contains commands for manipulating data.
***
***************************************************************
**************************************************************/

void cmd_bins()
{
	short int data_index=arg_short_int[0];
	int bin_size=arg_int[0];
	
	double *data_list_double;
	
	int *data_list_parameters;
	
	int data_number, i, j, num_bins;
	
	double *bin_averages;
	
	double average, stdev, sum_sq;
	
	if (data_input(data, data_parameters, &data_list_double, &data_list_parameters, data_index, data_num)==1) return;
	data_number=*data_list_parameters/sizeof(double);
	
	if (data_number%bin_size!=0) {printf ("The data set must be able to be broken into an integer number of bins.\n"); return;}
	num_bins=data_number/bin_size;
	bin_averages=malloc (sizeof(double)*data_number/bin_size);
	
	for (j=0; j<num_bins; j++)
	{
		*(bin_averages+j)=0;
		for (i=0; i<bin_size; i++)
		{
			*(bin_averages+j)+=*(data_list_double+j*bin_size+i);
		}
		*(bin_averages+j)/=(double)bin_size;
	}
	
	average=0; sum_sq=0;
	for (j=0; j<num_bins; j++)
	{
		average+=*(bin_averages+j);
		sum_sq+=pow(*(bin_averages+j),2);
	}
	average/=(double)num_bins;
	stdev=sqrt(sum_sq/(double)num_bins-pow(average,2));
	
	printf ("bin averages = %.10lf,  standard error = %.10lf\n", average, stdev/sqrt(num_bins));
	
	free (bin_averages);
	
	return;
}

void cmd_dd()
{
	data_delete(data, data_parameters, arg_short_int[0], data_num);
	return;
}

void cmd_disp()
{
	short int data_index=arg_short_int[0];
	int min=arg_int[0];
	int max=arg_int[1];
	
	double *data_list_double;
	
	void *data_list_parameters;
	
	if (data_input(data, data_parameters, &data_list_double, &data_list_parameters, data_index, data_num)==1) return;
	
	int i;
	
	for (i=min; i<=max; i++)
	{
		printf("%lf\n", *(data_list_double+i));
	}
	
	return;
}

void cmd_getvel2d()
{
	short int data_index_parameters_start=arg_short_int[0];
	short int data_index_parameters_end=arg_short_int[1];

	struct run2d_parameters *parameters_start;
	int *parameters_start_size;

	struct run2d_parameters *parameters_end;
	int *parameters_end_size;
	
	if (data_input(data, data_parameters, &parameters_start, &parameters_start_size, data_index_parameters_start, data_num)==1) return;
	if (data_input(data, data_parameters, &parameters_end, &parameters_end_size, data_index_parameters_end, data_num)==1) return;
	
	int xlen=parameters_start->xlen;
	double velocity=0;
	int x;
	
	// This loop computes the total eroded volume between the starting time and ending time.
	for (x=0; x<xlen; x++)
	{
		velocity+=(double)(*(parameters_end->height+x)-*(parameters_start->height+x));
	}
	velocity/=(double)xlen;
	velocity/=(parameters_end->time)-(parameters_start->time);

	printf("%lf\n", velocity);

	return;
}

void cmd_heights()
{
	short int data_index=arg_short_int[0];

	int x, y;
	
	struct run_parameters *p;
	int *p_size;
	
	if (data_input(data, data_parameters, &p, &p_size, data_index, data_num)==1) return result_error;

	printf("\n");
	for (y=0; y<p->ylen; y++)
	{
		for (x=0; x<p->xlen; x++)
		{
			printf("%d ",*(p->height+x+y*(p->xlen)));
		}
		printf("\n");
	}
}

void cmd_intf2dadd()
{
	short int data_index_parameters=arg_short_int[0];
	short int data_index_x_coordinate=arg_short_int[1];
	short int data_index_average_limit_shape=arg_short_int[2];
	
	struct run2d_parameters *parameters;
	int *parameters_size;
	
	double *x_coordinate;
	int *x_coordinate_size;
	
	double *average_limit_shape;
	int *average_limit_shape_size;
	
	if (data_input(data, data_parameters, &parameters, &parameters_size, data_index_parameters, data_num)==1) return;
	if (data_input(data, data_parameters, &x_coordinate, &x_coordinate_size, data_index_x_coordinate, data_num)==1) return;
	if (data_input(data, data_parameters, &average_limit_shape, &average_limit_shape_size, data_index_average_limit_shape, data_num)==1) return;
	
	int x, xlen;
	
	xlen=parameters->xlen;
	
	for (x=0; x<xlen; x++)
	{
		*(average_limit_shape+x)+=*(parameters->height+x);
	}
	
	return;
}

void cmd_intf2davg()
{
	short int data_index_parameters=arg_short_int[0];
	short int data_index_x_coordinate=arg_short_int[1];
	short int data_index_average_limit_shape=arg_short_int[2];
	int runs=arg_int[0];
	
	struct run2d_parameters *parameters;
	int *parameters_size;
	
	double *x_coordinate;
	int *x_coordinate_size;
	
	double *average_limit_shape;
	int *average_limit_shape_size;
	
	if (data_input(data, data_parameters, &parameters, &parameters_size, data_index_parameters, data_num)==1) return;
	if (data_input(data, data_parameters, &x_coordinate, &x_coordinate_size, data_index_x_coordinate, data_num)==1) return;
	if (data_input(data, data_parameters, &average_limit_shape, &average_limit_shape_size, data_index_average_limit_shape, data_num)==1) return;

	int x, xlen;
	
	xlen=parameters->xlen;
	
	for (x=0; x<xlen; x++)
	{
		*(average_limit_shape+x)/=(double)runs;
	}
	
	return;
}

void cmd_intf2ddat()
{
	short int data_index_parameters=arg_short_int[0];
	short int data_index_x_coordinate=arg_short_int[1];
	short int data_index_average_limit_shape=arg_short_int[2];
	
	struct run2d_parameters *parameters;
	int *parameters_size;
	
	double *x_coordinate;
	int *x_coordinate_size;
	
	double *average_limit_shape;
	int *average_limit_shape_size;
	
	if (data_input(data, data_parameters, &parameters, &parameters_size, data_index_parameters, data_num)==1) return;
	
	int xlen=parameters->xlen;

	if (data_output(data, data_parameters, &x_coordinate, &x_coordinate_size, sizeof(double)*xlen, sizeof(int), data_index_x_coordinate, data_num)==1) return result_error;
	if (data_output(data, data_parameters, &average_limit_shape, &average_limit_shape_size, sizeof(double)*xlen, sizeof(int), data_index_average_limit_shape, data_num)==1) return result_error;
	
	*x_coordinate_size=sizeof(double)*xlen;
	*average_limit_shape_size=sizeof(double)*xlen;
	
	int x;
	
	for (x=0; x<xlen; x++)
	{
		*(x_coordinate+x)=(double)x;
	}
	
	memset (average_limit_shape, 0, sizeof(double)*xlen);
	
	return;
}

void cmd_sd()
{
	int i;
	
	for (i=0; i<data_num; i++)
	{
		printf("%d  ", i);
		if (data[i]!=0) printf("occupied\n"); else printf("free\n");
	}
	
	return;
}

