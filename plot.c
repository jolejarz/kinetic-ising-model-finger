/**************************************************************
***************************************************************
*** 
***   plot.c
***
***   Jason Olejarz
***   2011-01-27
***
***   This file contains all graphics functions for ising3d.
***
***************************************************************
**************************************************************/

#include "includes.h"

void animate_3d(struct run_parameters *parameters, int *flips, double edge_alpha, int steps_interval, double time_delay, int max_height, short int save_frames, char data_filename[], FILE *data, FILE *plot)
{
	int xlen=parameters->xlen;
	int ylen=parameters->ylen;
	int steps=parameters->steps;
	
	int area=xlen;
	
	int x, y, i;
	
	fprintf(data, "%d\n", xlen);
	fprintf(data, "%d\n", ylen);
	fprintf(data, "%d\n", max_height);
	fprintf(data, "%d\n", steps);
	fprintf(data, "%d\n", (int)save_frames);

	for (i=0; i<steps; i++)
	{
		fprintf(data, "%d\n", (int)(*(flips+2*i)));
		fprintf(data, "%d\n", (int)(*(flips+2*i+1)));
	}
	
	fprintf(plot, "plotdata=fopen('%s', 'r');\n", data_filename);
	fprintf(plot, "\n");
	fprintf(plot, "xlen=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "ylen=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "max_height=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "steps=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "save_frames=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "\n");
	fprintf(plot, "imagecount=0;\n");
	fprintf(plot, "if save_frames==1\n");
	fprintf(plot, "	print('-djpeg', strcat(num2str(imagecount, '%%03d'), '.jpg'));\n");
	fprintf(plot, "end\n");
	fprintf(plot, "\n");
	fprintf(plot, "for i=1:steps\n");
	fprintf(plot, "	j=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "	flip=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "\n");
	fprintf(plot, "	x=mod(j,xlen);\n");
	fprintf(plot, "	y=floor(j/xlen);\n");
	fprintf(plot, "\n");
	fprintf(plot, "	if flip==2\n");
	fprintf(plot, "		z=xy_array(x+1, y+1);\n");
	fprintf(plot, "\n");
	fprintf(plot, "		delete(hxy(x+1, y+1));\n");
	fprintf(plot, "\n");
	fprintf(plot, "		if x==0 || xy_array(x, y+1)>xy_array(x+1, y+1)\n");
	fprintf(plot, "			delete(hyz1(y+1, z+1));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "		if x==xlen-1 || xy_array(x+2, y+1)>xy_array(x+1, y+1)\n");
	fprintf(plot, "			delete(hyz2(y+1, z+1));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "		if y==0 || xy_array(x+1, y)>xy_array(x+1, y+1)\n");
	fprintf(plot, "			delete(hzx1(z+1, x+1));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "		if y==ylen-1 || xy_array(x+1, y+2)>xy_array(x+1, y+1)\n");
	fprintf(plot, "			delete(hzx2(z+1, x+1));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "\n");
	fprintf(plot, "		xy_array(x+1, y+1)=xy_array(x+1, y+1)+1;\n");
	fprintf(plot, "		hxy(x+1, y+1)=patch([x x+1 x+1 x], [y y y+1 y+1], [z+1 z+1 z+1 z+1], 'r', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "\n");
	fprintf(plot, "		if x>0 && xy_array(x, y+1)<xy_array(x+1, y+1)\n");
	fprintf(plot, "			hyz2(y+1, z+1)=patch([x x x x], [y y+1 y+1 y], [z z z+1 z+1], 'g', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "		end\n");
	fprintf(plot, "		if x<xlen-1 && xy_array(x+2, y+1)<xy_array(x+1, y+1)\n");
	fprintf(plot, "			hyz1(y+1, z+1)=patch([x+1 x+1 x+1 x+1], [y y+1 y+1 y], [z z z+1 z+1], 'g', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "		end\n");
	fprintf(plot, "		if y>0 && xy_array(x+1, y)<xy_array(x+1, y+1)\n");
	fprintf(plot, "			hzx2(z+1, x+1)=patch([x x x+1 x+1], [y y y y], [z z+1 z+1 z], 'b', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "		end\n");
	fprintf(plot, "		if y<ylen-1 && xy_array(x+1, y+2)<xy_array(x+1, y+1)\n");
	fprintf(plot, "			hzx1(z+1, x+1)=patch([x x x+1 x+1], [y+1 y+1 y+1 y+1], [z z+1 z+1 z], 'b', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "		end\n");
	fprintf(plot, "	end\n");
	fprintf(plot, "\n");
	fprintf(plot, "	if flip==1\n");
	fprintf(plot, "		z=xy_array(x+1, y+1)-1;\n");
	fprintf(plot, "\n");
	fprintf(plot, "		delete(hxy(x+1, y+1));\n");
	fprintf(plot, "\n");
	fprintf(plot, "		if x>0 && xy_array(x, y+1)<xy_array(x+1, y+1)\n");
	fprintf(plot, "			delete(hyz2(y+1, z+1));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "		if x<xlen-1 && xy_array(x+2, y+1)<xy_array(x+1, y+1)\n");
	fprintf(plot, "			delete(hyz1(y+1, z+1));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "		if y>0 && xy_array(x+1, y)<xy_array(x+1, y+1)\n");
	fprintf(plot, "			delete(hzx2(z+1, x+1));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "		if y<ylen-1 && xy_array(x+1, y+2)<xy_array(x+1, y+1)\n");
	fprintf(plot, "			delete(hzx1(z+1, x+1));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "\n");
	fprintf(plot, "		xy_array(x+1, y+1)=xy_array(x+1, y+1)-1;\n");
	fprintf(plot, "		hxy(x+1, y+1)=patch([x x+1 x+1 x], [y y y+1 y+1], [z z z z], 'r', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "\n");
	fprintf(plot, "		if x==0 || xy_array(x, y+1)>xy_array(x+1,y+1)\n");
	fprintf(plot, "			hyz1(y+1, z+1)=patch([x x x x], [y y+1 y+1 y], [z z z+1 z+1], 'g', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "		end\n");
	fprintf(plot, "		if x==xlen-1 || xy_array(x+2, y+1)>xy_array(x+1,y+1)\n");
	fprintf(plot, "			hyz2(y+1, z+1)=patch([x+1 x+1 x+1 x+1], [y y+1 y+1 y], [z z z+1 z+1], 'g', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "		end\n");
	fprintf(plot, "		if y==0 || xy_array(x+1, y)>xy_array(x+1,y+1)\n");
	fprintf(plot, "			hzx1(z+1, x+1)=patch([x x x+1 x+1], [y y y y], [z z+1 z+1 z], 'b', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "		end\n");
	fprintf(plot, "		if y==ylen-1 || xy_array(x+1, y+2)>xy_array(x+1,y+1)\n");
	fprintf(plot, "			hzx2(z+1, x+1)=patch([x x x+1 x+1], [y+1 y+1 y+1 y+1], [z z+1 z+1 z], 'b', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "		end\n");
	fprintf(plot, "	end\n");
	fprintf(plot, "\n");
	fprintf(plot, "	if mod(i,%d)==0\n", steps_interval);
	fprintf(plot, "		pause(%lf)\n", time_delay);
	fprintf(plot, "		drawnow\n");
	fprintf(plot, "\n");
	fprintf(plot, "		imagecount=imagecount+1;\n");
	fprintf(plot, "		if save_frames==1\n");
	fprintf(plot, "			print('-djpeg', strcat(num2str(imagecount, '%%03d'), '.jpg'));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "	end\n");
	fprintf(plot, "end\n");

	return;
}

void animate_3d_real_time(struct run_parameters *parameters, int *flips, double edge_alpha, double *time, int beginning_step, int steps, double beginning_time, double ending_time, double time_interval, double time_delay, int max_height, short int save_frames, char data_filename[], FILE *data, FILE *plot)
{
	int xlen=parameters->xlen;
	int ylen=parameters->ylen;
	
	int area=xlen;
	
	int x, y, xminus, xplus, yminus, yplus, i;

	fprintf(data, "%d\n", xlen);
	fprintf(data, "%d\n", ylen);
	fprintf(data, "%d\n", max_height);
	fprintf(data, "%d\n", beginning_step);
	fprintf(data, "%d\n", steps);
	fprintf(data, "%d\n", (int)save_frames);

	for (i=beginning_step; i<beginning_step+steps; i++)
	{
		fprintf(data, "%d\n", (int)(*(flips+2*i)));
		fprintf(data, "%d\n", (int)(*(flips+2*i+1)));
		fprintf(data, "%f\n", (float)(*(time+i)));
	}
	
	fprintf(plot, "plotdata=fopen('%s', 'r');\n", data_filename);
	fprintf(plot, "\n");
	fprintf(plot, "xlen=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "ylen=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "max_height=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "beginning_step=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "steps=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "save_frames=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "\n");
	fprintf(plot, "last_time=0;\n");
	fprintf(plot, "\n");
	fprintf(plot, "title('time = 0', 'FontSize', 20)\n");
	fprintf(plot, "drawnow\n");
	fprintf(plot, "\n");
	fprintf(plot, "imagecount=0;\n");
	fprintf(plot, "if save_frames==1\n");
	fprintf(plot, "	print('-djpeg', strcat(num2str(imagecount, '%%03d'), '.jpg'));\n");
	fprintf(plot, "end\n");
	fprintf(plot, "\n");
	fprintf(plot, "for i=1:steps\n");
	fprintf(plot, "	j=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "	flip=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "	time=fscanf(plotdata, '%%f', 1);\n");
	fprintf(plot, "\n");
	fprintf(plot, "	x=mod(j,xlen);\n");
	fprintf(plot, "	y=floor(j/xlen);\n");
	fprintf(plot, "\n");
	fprintf(plot, "	if flip==2\n");
	fprintf(plot, "		z=xy_array(x+1, y+1);\n");
	fprintf(plot, "\n");
	fprintf(plot, "		delete(hxy(x+1, y+1));\n");
	fprintf(plot, "\n");
	fprintf(plot, "		if x==0 || xy_array(x, y+1)>xy_array(x+1, y+1)\n");
	fprintf(plot, "			delete(hyz1(y+1, z+1));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "		if x==xlen-1 || xy_array(x+2, y+1)>xy_array(x+1, y+1)\n");
	fprintf(plot, "			delete(hyz2(y+1, z+1));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "		if y==0 || xy_array(x+1, y)>xy_array(x+1, y+1)\n");
	fprintf(plot, "			delete(hzx1(z+1, x+1));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "		if y==ylen-1 || xy_array(x+1, y+2)>xy_array(x+1, y+1)\n");
	fprintf(plot, "			delete(hzx2(z+1, x+1));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "\n");
	fprintf(plot, "		xy_array(x+1, y+1)=xy_array(x+1, y+1)+1;\n");
	fprintf(plot, "		hxy(x+1, y+1)=patch([x x+1 x+1 x], [y y y+1 y+1], [z+1 z+1 z+1 z+1], 'r', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "\n");
	fprintf(plot, "		if x>0 && xy_array(x, y+1)<xy_array(x+1, y+1)\n");
	fprintf(plot, "			hyz2(y+1, z+1)=patch([x x x x], [y y+1 y+1 y], [z z z+1 z+1], 'g', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "		end\n");
	fprintf(plot, "		if x<xlen-1 && xy_array(x+2, y+1)<xy_array(x+1, y+1)\n");
	fprintf(plot, "			hyz1(y+1, z+1)=patch([x+1 x+1 x+1 x+1], [y y+1 y+1 y], [z z z+1 z+1], 'g', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "		end\n");
	fprintf(plot, "		if y>0 && xy_array(x+1, y)<xy_array(x+1, y+1)\n");
	fprintf(plot, "			hzx2(z+1, x+1)=patch([x x x+1 x+1], [y y y y], [z z+1 z+1 z], 'b', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "		end\n");
	fprintf(plot, "		if y<ylen-1 && xy_array(x+1, y+2)<xy_array(x+1, y+1)\n");
	fprintf(plot, "			hzx1(z+1, x+1)=patch([x x x+1 x+1], [y+1 y+1 y+1 y+1], [z z+1 z+1 z], 'b', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "		end\n");
	fprintf(plot, "	end\n");
	fprintf(plot, "\n");
	fprintf(plot, "	if flip==1\n");
	fprintf(plot, "		z=xy_array(x+1, y+1)-1;\n");
	fprintf(plot, "\n");
	fprintf(plot, "		delete(hxy(x+1, y+1));\n");
	fprintf(plot, "\n");
	fprintf(plot, "		if x>0 && xy_array(x, y+1)<xy_array(x+1, y+1)\n");
	fprintf(plot, "			delete(hyz2(y+1, z+1));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "		if x<xlen-1 && xy_array(x+2, y+1)<xy_array(x+1, y+1)\n");
	fprintf(plot, "			delete(hyz1(y+1, z+1));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "		if y>0 && xy_array(x+1, y)<xy_array(x+1, y+1)\n");
	fprintf(plot, "			delete(hzx2(z+1, x+1));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "		if y<ylen-1 && xy_array(x+1, y+2)<xy_array(x+1, y+1)\n");
	fprintf(plot, "			delete(hzx1(z+1, x+1));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "\n");
	fprintf(plot, "		xy_array(x+1, y+1)=xy_array(x+1, y+1)-1;\n");
	fprintf(plot, "		hxy(x+1, y+1)=patch([x x+1 x+1 x], [y y y+1 y+1], [z z z z], 'r', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "\n");
	fprintf(plot, "		if x==0 || xy_array(x, y+1)>xy_array(x+1,y+1)\n");
	fprintf(plot, "			hyz1(y+1, z+1)=patch([x x x x], [y y+1 y+1 y], [z z z+1 z+1], 'g', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "		end\n");
	fprintf(plot, "		if x==xlen-1 || xy_array(x+2, y+1)>xy_array(x+1,y+1)\n");
	fprintf(plot, "			hyz2(y+1, z+1)=patch([x+1 x+1 x+1 x+1], [y y+1 y+1 y], [z z z+1 z+1], 'g', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "		end\n");
	fprintf(plot, "		if y==0 || xy_array(x+1, y)>xy_array(x+1,y+1)\n");
	fprintf(plot, "			hzx1(z+1, x+1)=patch([x x x+1 x+1], [y y y y], [z z+1 z+1 z], 'b', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "		end\n");
	fprintf(plot, "		if y==ylen-1 || xy_array(x+1, y+2)>xy_array(x+1,y+1)\n");
	fprintf(plot, "			hzx2(z+1, x+1)=patch([x x x+1 x+1], [y+1 y+1 y+1 y+1], [z z+1 z+1 z], 'b', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "		end\n");
	fprintf(plot, "	end\n");
	fprintf(plot, "\n");
	fprintf(plot, "	if time-last_time>=%lf || i==steps\n",time_interval);
	fprintf(plot, "		title(['time = ', num2str(time)], 'FontSize', 20)\n");
	fprintf(plot, "		pause(%lf)\n", time_delay);
	fprintf(plot, "		drawnow\n");
	fprintf(plot, "\n");
	fprintf(plot, "		last_time=last_time+%lf;\n",time_interval);
	fprintf(plot, "\n");
	fprintf(plot, "		imagecount=imagecount+1;\n");
	fprintf(plot, "		if save_frames==1\n");
	fprintf(plot, "			print('-djpeg', strcat(num2str(imagecount, '%%03d'), '.jpg'));\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "	end\n");
	fprintf(plot, "end\n");

	return;
}

void plot_2d(struct run_parameters *parameters, FILE *data)
{
	int x;
	int xlen=parameters->xlen;

	for (x=0; x<xlen; x++)
	{
		fprintf (data, "%lf %d\n", (double)x, *(parameters->height+x));
	}

	return;
}

void plot_3d(struct run_parameters *parameters, double edge_alpha, int max_height, char data_filename[], FILE *data, FILE *plot)
{
	int xlen=parameters->xlen;
	int ylen=parameters->ylen;

	int x, y, xminus, xplus, yminus, yplus, i;

	fprintf(data, "%d\n", xlen);
	fprintf(data, "%d\n", ylen);
	fprintf(data, "%d\n", max_height);

	for (i=0; i<xlen*ylen; i++)
	{
		fprintf(data, "%d\n", *(parameters->height_initial+i));
	}
	
	fprintf(plot, "plotdata=fopen('%s', 'r');\n", data_filename);
	fprintf(plot, "\n");
	fprintf(plot, "xlen=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "ylen=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "max_height=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "\n");
	fprintf(plot, "figure\n");
	fprintf(plot, "axis('off', 'equal', [0 xlen 0 ylen 0 max_height])\n");
	fprintf(plot, "\n");
	fprintf(plot, "xy_array=zeros(xlen, ylen);\n");
	fprintf(plot, "\n");
	fprintf(plot, "hxy=zeros(xlen, ylen);\n");
	fprintf(plot, "hyz1=zeros(ylen, max_height);\n");
	fprintf(plot, "hyz2=zeros(ylen, max_height);\n");
	fprintf(plot, "hzx1=zeros(max_height, xlen);\n");
	fprintf(plot, "hzx2=zeros(max_height, xlen);\n");
	fprintf(plot, "\n");
	fprintf(plot, "for y=0:ylen-1\n");
	fprintf(plot, "	for x=0:xlen-1\n");
	fprintf(plot, "		z=fscanf(plotdata, '%%d', 1);\n");
	fprintf(plot, "		xy_array(x+1, y+1)=z;\n");
	fprintf(plot, "\n");
	fprintf(plot, "		hxy(x+1, y+1)=patch([x x+1 x+1 x], [y y y+1 y+1], [z z z z], 'r', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "	end\n");
	fprintf(plot, "end\n");
	fprintf(plot, "\n");
	fprintf(plot, "for y=0:ylen-1\n");
	fprintf(plot, "	for x=0:xlen-1\n");
	fprintf(plot, "		for z=xy_array(x+1, y+1):max_height-1\n");
	fprintf(plot, "			if x==0 || xy_array(x, y+1)>z\n");
	fprintf(plot, "				hyz1(y+1, z+1)=patch([x x x x], [y y+1 y+1 y], [z z z+1 z+1], 'g', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "			end\n");
	fprintf(plot, "			if x==xlen-1 || xy_array(x+2, y+1)>z\n");
	fprintf(plot, "				hyz2(y+1, z+1)=patch([x+1 x+1 x+1 x+1], [y y+1 y+1 y], [z z z+1 z+1], 'g', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "			end\n");
	fprintf(plot, "			if y==0 || xy_array(x+1, y)>z\n");
	fprintf(plot, "				hzx1(z+1, x+1)=patch([x x x+1 x+1], [y y y y], [z z+1 z+1 z], 'b', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "			end\n");
	fprintf(plot, "			if y==ylen-1 || xy_array(x+1, y+2)>z\n");
	fprintf(plot, "				hzx2(z+1, x+1)=patch([x x x+1 x+1], [y+1 y+1 y+1 y+1], [z z+1 z+1 z], 'b', 'EdgeAlpha', %lf);\n", edge_alpha);
	fprintf(plot, "			end\n");
	fprintf(plot, "		end\n");
	fprintf(plot, "	end\n");
	fprintf(plot, "end\n");

	return;
}

void plot_diag_3d(struct run_parameters *parameters, FILE *data, short int average)
{
	int x, i;
	int xlen=parameters->xlen;

	if (average==1)
	{
		x=0;
		for (i=0; i<xlen*xlen; i+=xlen+1)
		{
			fprintf (data, "%lf %lf\n", (double)x, *(parameters->average_height+i));
			x++;
		}
	}
	else
	{
		x=0;
		for (i=0; i<xlen*xlen; i+=xlen+1)
		{
			fprintf (data, "%lf %d\n", (double)x, *(parameters->height+i));
			x++;
		}
	}

	return;
}

void plot_diag_4d(struct run_parameters_4d *parameters, FILE *data, short int average)
{
	int x, i;
	int xlen=parameters->xlen;

	if (average==1)
	{
		x=0;
		for (i=0; i<xlen*xlen*xlen; i+=xlen*xlen+xlen+1)
		{
			fprintf (data, "%lf %lf\n", (double)x, *(parameters->average_height+i));
			x++;
		}
	}
	else
	{
		x=0;
		for (i=0; i<xlen*xlen*xlen; i+=xlen*xlen+xlen+1)
		{
			fprintf (data, "%lf %d\n", (double)x, *(parameters->height+i));
			x++;
		}
	}

	return;
}

void plot_plane_3d_a(struct run_parameters *parameters, FILE *data, short int average, int x_value, int y_value)
{
	int x, y, a, i;
	int xlen=parameters->xlen;
	int ylen=parameters->ylen;

	if (average==1)
	{
		x=x_value;
		y=y_value;
		a=0;
		while (x<xlen && y<ylen)
		{
			fprintf (data, "%lf %lf\n", (double)a, *(parameters->average_height+x+y*xlen));
			x++; y++; a++;
		}

		x=x_value-1;
		y=y_value-1;
		a=-1;
		while (x>=0 && y>=0)
		{
			fprintf (data, "%lf %lf\n", (double)a, *(parameters->average_height+x+y*xlen));
			x--; y--; a--;
		}
	}
	else
	{
		x=x_value;
		y=y_value;
		a=0;
		while (x<xlen && y<ylen)
		{
			fprintf (data, "%lf %d\n", (double)a, *(parameters->height+x+y*xlen));
			x++; y++; a++;
		}

		x=x_value-1;
		y=y_value-1;
		a=-1;
		while (x>=0 && y>=0)
		{
			fprintf (data, "%lf %d\n", (double)a, *(parameters->height+x+y*xlen));
			x--; y--; a--;
		}
	}
	
	return;
}

void plot_plane_3d_b(struct run_parameters *parameters, FILE *data, short int average, int x_value, int y_value)
{
	int x, y, b, i;
	int xlen=parameters->xlen;
	int ylen=parameters->ylen;

	if (average==1)
	{
		x=x_value;
		y=y_value;
		b=0;
		while (x<xlen && y>=0)
		{
			fprintf (data, "%lf %lf\n", (double)b, *(parameters->average_height+x+y*xlen));
			x++; y--; b++;
		}

		x=x_value-1;
		y=y_value+1;
		b=-1;
		while (x>=0 && y<ylen)
		{
			fprintf (data, "%lf %lf\n", (double)b, *(parameters->average_height+x+y*xlen));
			x--; y++; b--;
		}
	}
	else
	{
		x=x_value;
		y=y_value;
		b=0;
		while (x<xlen && y>=0)
		{
			fprintf (data, "%lf %d\n", (double)b, *(parameters->height+x+y*xlen));
			x++; y--; b++;
		}

		x=x_value-1;
		y=y_value+1;
		b=-1;
		while (x>=0 && y<ylen)
		{
			fprintf (data, "%lf %d\n", (double)b, *(parameters->height+x+y*xlen));
			x--; y++; b--;
		}
	}
	
	return;
}

void plot_plane_3d_x(struct run_parameters *parameters, FILE *data, short int average, int y_value)
{
	int x, i;
	int xlen=parameters->xlen;

	if (average==1)
	{
		x=0;
		for (i=y_value*xlen; i<xlen+y_value*xlen; i++)
		{
			fprintf (data, "%lf %lf\n", (double)x, *(parameters->average_height+i));
			x++;
		}
	}
	else
	{
		x=0;
		for (i=y_value*xlen; i<xlen+y_value*xlen; i++)
		{
			fprintf (data, "%lf %d\n", (double)x, *(parameters->height+i));
			x++;
		}
	}
	
	return;
}

void plot_plane_3d_y(struct run_parameters *parameters, FILE *data, short int average, int x_value)
{
	int y, i;
	int xlen=parameters->xlen;
	int ylen=parameters->ylen;

	if (average==1)
	{
		y=0;
		for (i=x_value; i<x_value+ylen*xlen; i+=xlen)
		{
			fprintf (data, "%lf %lf\n", (double)y, *(parameters->average_height+i));
			y++;
		}
	}
	else
	{
		y=0;
		for (i=x_value; i<x_value+ylen*xlen; i+=xlen)
		{
			fprintf (data, "%lf %d\n", (double)y, *(parameters->height+i));
			y++;
		}
	}
	
	return;
}

void plot_plane_4d_x(struct run_parameters_4d *parameters, FILE *data, short int average, int y_value, int q_value)
{
	int x, i;
	int xlen=parameters->xlen;
	int ylen=parameters->ylen;

	if (average==1)
	{
		x=0;
		for (i=y_value*xlen+q_value*xlen*ylen; i<xlen+y_value*xlen+q_value*xlen*ylen; i++)
		{
			fprintf (data, "%lf %lf\n", (double)x, *(parameters->average_height+i));
			x++;
		}
	}
	else
	{
		x=0;
		for (i=y_value*xlen+q_value*xlen*ylen; i<xlen+y_value*xlen+q_value*xlen*ylen; i++)
		{
			fprintf (data, "%lf %d\n", (double)x, *(parameters->height+i));
			x++;
		}
	}
	
	return;
}

void plot_plane_4d_y(struct run_parameters_4d *parameters, FILE *data, short int average, int x_value, int q_value)
{
	int y, i;
	int xlen=parameters->xlen;
	int ylen=parameters->ylen;

	if (average==1)
	{
		y=0;
		for (i=x_value+q_value*xlen*ylen; i<x_value+ylen*xlen+q_value*xlen*ylen; i+=xlen)
		{
			fprintf (data, "%lf %lf\n", (double)y, *(parameters->average_height+i));
			y++;
		}
	}
	else
	{
		y=0;
		for (i=x_value+q_value*xlen*ylen; i<x_value+ylen*xlen+q_value*xlen*ylen; i+=xlen)
		{
			fprintf (data, "%lf %d\n", (double)y, *(parameters->height+i));
			y++;
		}
	}
	
	return;
}

void plot_plane_4d_q(struct run_parameters_4d *parameters, FILE *data, short int average, int x_value, int y_value)
{
	int q, i;
	int xlen=parameters->xlen;
	int ylen=parameters->ylen;
	int qlen=parameters->qlen;

	if (average==1)
	{
		q=0;
		for (i=x_value+y_value*xlen; i<x_value+y_value*xlen+qlen*xlen*ylen; i+=xlen*ylen)
		{
			fprintf (data, "%lf %lf\n", (double)q, *(parameters->average_height+i));
			q++;
		}
	}
	else
	{
		q=0;
		for (i=x_value+y_value*xlen; i<x_value+y_value*xlen+qlen*xlen*ylen; i+=xlen*ylen)
		{
			fprintf (data, "%lf %d\n", (double)q, *(parameters->height+i));
			q++;
		}
	}
	
	return;
}

