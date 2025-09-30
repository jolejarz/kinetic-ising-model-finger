/**************************************************************
***************************************************************
*** 
***   commands.h
***
***   Jason Olejarz
***   2011-01-25
***
***   This file sets up the command arrays.
***
***************************************************************
**************************************************************/

enum {type_double, type_int, type_short_int, type_string, type_unsigned_long_int};

double arg_double[32];
int arg_int[32];
short int arg_short_int[32];
char arg_string[32][32];
unsigned long int arg_unsigned_long_int[32];

// data
void cmd_bins();
void cmd_dd();
void cmd_disp();
void cmd_getvel2d();
void cmd_heights();
void cmd_intf2dadd();
void cmd_intf2davg();
void cmd_intf2ddat();
void cmd_sd();
// file
void cmd_load2d();
void cmd_load2dnnn();
void cmd_load3d();
void cmd_load3davg();
void cmd_save();
void cmd_save2d();
void cmd_save3d();
void cmd_save3davg();
void cmd_load4d();
void cmd_load4davg();
void cmd_save4d();
void cmd_save4davg();
void cmd_savetext();
void cmd_xy();
// list
void cmd_dl();
void cmd_sl();
// loop
void cmd_lp();
void cmd_lpseed();
void cmd_tsc();
// plot
void cmd_an3d();
void cmd_an3drt();
void cmd_diag3d();
void cmd_diag4d();
void cmd_plane3da();
void cmd_plane3db();
void cmd_plane3dx();
void cmd_plane3dy();
void cmd_plane4dx();
void cmd_plane4dy();
void cmd_plane4dq();
void cmd_plot2d();
void cmd_plot3d();
// run
void cmd_run2d();
void cmd_run2dnnn();
void cmd_run3d();
void cmd_run4d();
// save
void cmd_fs();
void cmd_ft();
// set
void cmd_cpcur();
void cmd_rnglcg();
void cmd_rngmt();
void cmd_seed();
void cmd_set2d();
void cmd_set2dnnn();
void cmd_set3d();
void cmd_set4d();
void cmd_settsc();
// step
void cmd_avgh3d();
void cmd_avgh4d();
void cmd_checkgt0();
void cmd_checkgt2L();
void cmd_flips();
void cmd_time();
void cmd_trigs();
void cmd_trigt();
void cmd_vel2d();
void cmd_vel();
void cmd_vel4d();
void cmd_volume();

int main();

char *cmd_name[]=
{
	/* data */
	"bins",
	"dd",
	"disp",
	"getvel2d",
	"heights",
	"intf2dadd",
	"intf2davg",
	"intf2ddat",
	"sd",
	/* file */
	"load2d",
	"load2dnnn",
	"load3d",
	"load3davg",
	"save",
	"save2d",
	"save3d",
	"save3davg",
	"load4d",
	"load4davg",
	"save4d",
	"save4davg",
	"savetext",
	"xy",
	/* list */
	"dl",
	"sl",
	/* loop */
	"lp",
	"lpseed",
	"tsc",
	/* plot */
	"an3d",
	"an3drt",
	"diag3d",
	"diag4d",
	"plane3da",
	"plane3db",
	"plane3dx",
	"plane3dy",
	"plane4dx",
	"plane4dy",
	"plane4dq",
	"plot2d",
	"plot3d",
	/* run */
	"run2d",
	"run2dnnn",
	"run3d",
	"run4d",
	/* save */
	"fs",
	"ft",
	/* set */
	"cpcur",
	"rnglcg",
	"rngmt",
	"seed",
	"set2d",
	"set2dnnn",
	"set3d",
	"set4d",
	"settsc",
	/* step */
	"avgh3d",
	"avgh4d",
	"checkgt0",
	"checkgt2L",
	"flips",
	"time",
	"trigs",
	"trigt",
	"vel2d",
	"vel",
	"vel4d",
	"volume",
	/* exit / quit */
	"exit",
	"quit"
};
void (*functions[])()=
{
	/* data */
	cmd_bins,
	cmd_dd,
	cmd_disp,
	cmd_getvel2d,
	cmd_heights,
	cmd_intf2dadd,
	cmd_intf2davg,
	cmd_intf2ddat,
	cmd_sd,
	/* file */
	cmd_load2d,
	cmd_load2dnnn,
	cmd_load3d,
	cmd_load3davg,
	cmd_save,
	cmd_save2d,
	cmd_save3d,
	cmd_save3davg,
	cmd_load4d,
	cmd_load4davg,
	cmd_save4d,
	cmd_save4davg,
	cmd_savetext,
	cmd_xy,
	/* list */
	cmd_dl,
	cmd_sl,
	/* loop */
	cmd_lp,
	cmd_lpseed,
	cmd_tsc,
	/* plot */
	cmd_an3d,
	cmd_an3drt,
	cmd_diag3d,
	cmd_diag4d,
	cmd_plane3da,
	cmd_plane3db,
	cmd_plane3dx,
	cmd_plane3dy,
	cmd_plane4dx,
	cmd_plane4dy,
	cmd_plane4dq,
	cmd_plot2d,
	cmd_plot3d,
	/* run */
	cmd_run2d,
	cmd_run2dnnn,
	cmd_run3d,
	cmd_run4d,
	/* save */
	cmd_fs,
	cmd_ft,
	/* set */
	cmd_cpcur,
	cmd_rnglcg,
	cmd_rngmt,
	cmd_seed,
	cmd_set2d,
	cmd_set2dnnn,
	cmd_set3d,
	cmd_set4d,
	cmd_settsc,
	/* step */
	cmd_avgh3d,
	cmd_avgh4d,
	cmd_checkgt0,
	cmd_checkgt2L,
	cmd_flips,
	cmd_time,
	cmd_trigs,
	cmd_trigt,
	cmd_vel2d,
	cmd_vel,
	cmd_vel4d,
	cmd_volume,
	/* exit / quit */
	0,
	0
};
int num_args[]=
{
	/* data */
		/* bins */	2,
		/* dd */	1,
		/* disp */	3,
		/* getvel2d */	2,
		/* heights */	1,
		/* intf2dadd */	3,
		/* intf2davg */	4,
		/* intf2ddat */	3,
		/* sd */	0,
	/* file */
		/* load2d */	2,
		/* load2dnnn */	2,
		/* load3d */	3,
		/* load3davg */	3,
		/* save */	2,
		/* save2d */	2,
		/* save3d */	2,
		/* save3davg */	2,
		/* load4d */	3,
		/* load4davg */	3,
		/* save4d */	2,
		/* save4davg */	2,
		/* savetext */	2,
		/* xy */	3,
	/* list */
		/* dl */	2,
		/* sl */	1,
	/* loop */
		/* lp */	3,
		/* lpseed */	5,
		/* tsc */	2,
	/* plot */
		/* an3d */	9,
		/* an3drt */	12,
		/* diag3d */	3,
		/* diag4d */	3,
		/* plane3da */	5,
		/* plane3db */	5,
		/* plane3dx */	4,
		/* plane3dy */	4,
		/* plane4dx */	5,
		/* plane4dy */	5,
		/* plane4dq */	5,
		/* plot2d */	2,
		/* plot3d */	5,
	/* run */
		/* run2d */	1,
		/* run2dnnn */	1,
		/* run3d */	1,
		/* run4d */	1,
	/* save */
		/* fs */	4,
		/* ft */	4,
	/* set */
		/* cpcur */	1,
		/* rnglcg */	1,
		/* rngmt */	1,
		/* seed */	3,
		/* set2d */	5,
		/* set2dnnn */	7,
		/* set3d */	6,
		/* set4d */	7,
		/* settsc */	1,
	/* step */
		/* avgh3d */	4,
		/* avgh4d */	4,
		/* checkgt0 */	2,
		/* checkgt2L */	2,
		/* flips */	3,
		/* time */	4,
		/* trigs */	5,
		/* trigt */	5,
		/* vel2d */	4,
		/* vel */	4,
		/* vel4d */	4,
		/* volume */	4,
	/* exit / quit */
		/* exit */	0,
		/* quit */	0
};
int arg_types[][32]=
{
	/* data */
		/* bins */	{type_short_int, type_int},
		/* dd */	{type_short_int},
		/* disp */	{type_short_int, type_int, type_int},
		/* getvel2d */	{type_short_int, type_short_int},
		/* heights */	{type_short_int},
		/* intf2dadd */ {type_short_int, type_short_int, type_short_int},
		/* intf2davg */ {type_short_int, type_short_int, type_short_int, type_int},
		/* intf2ddat */ {type_short_int, type_short_int, type_short_int},
		/* sd */	{},
	/* file */
		/* load2d */	{type_short_int, type_string},
		/* load2dnnn */	{type_short_int, type_string},
		/* load3d */	{type_short_int, type_string, type_int},
		/* load3davg */	{type_short_int, type_string, type_int},
		/* save */	{type_short_int, type_string},
		/* save2d */	{type_short_int, type_string},
		/* save3d */	{type_short_int, type_string},
		/* save3davg */	{type_short_int, type_string},
		/* load4d */	{type_short_int, type_string, type_int},
		/* load4davg */	{type_short_int, type_string, type_int},
		/* save4d */	{type_short_int, type_string},
		/* save4davg */	{type_short_int, type_string},
		/* savetext */	{type_short_int, type_string},
		/* xy */	{type_short_int, type_short_int, type_string},
	/* list */
		/* dl */	{type_short_int, type_short_int},
		/* sl */	{type_short_int},
	/* loop */
		/* lp */	{type_short_int, type_int, type_short_int},
		/* lpseed */	{type_short_int, type_short_int, type_short_int, type_short_int, type_int},
		/* tsc */	{type_short_int, type_short_int},
	/* plot */
		/* an3d */	{type_short_int, type_short_int, type_double, type_int, type_double, type_int, type_short_int, type_string, type_string},
		/* an3drt */	{type_short_int, type_short_int, type_double, type_short_int, type_double, type_double, type_double, type_double, type_int, type_short_int, type_string, type_string},
		/* diag3d */	{type_short_int, type_string, type_short_int},
		/* diag4d */	{type_short_int, type_string, type_short_int},
		/* plane3da */	{type_short_int, type_string, type_short_int, type_int, type_int},
		/* plane3db */	{type_short_int, type_string, type_short_int, type_int, type_int},
		/* plane3dx */	{type_short_int, type_string, type_short_int, type_int},
		/* plane3dy */	{type_short_int, type_string, type_short_int, type_int},
		/* plane4dx */	{type_short_int, type_string, type_short_int, type_int, type_int},
		/* plane4dy */	{type_short_int, type_string, type_short_int, type_int, type_int},
		/* plane4dq */	{type_short_int, type_string, type_short_int, type_int, type_int},
		/* plot2d */	{type_short_int, type_string},
		/* plot3d */	{type_short_int, type_double, type_int, type_string, type_string},
	/* run */
		/* run2d */	{type_short_int},
		/* run2dnnn */	{type_short_int},
		/* run3d */	{type_short_int},
		/* run4d */	{type_short_int},
	/* save */
		/* fs */	{type_short_int, type_short_int, type_short_int, type_int},
		/* ft */	{type_short_int, type_short_int, type_short_int, type_int},
	/* set */
		/* cpcur */	{type_short_int},
		/* rnglcg */	{type_short_int},
		/* rngmt */	{type_short_int},
		/* seed */	{type_short_int, type_double, type_double},
		/* set2d */	{type_short_int, type_short_int, type_int, type_unsigned_long_int, type_double},
		/* set2dnnn */	{type_short_int, type_short_int, type_int, type_unsigned_long_int, type_double, type_double, type_double},
		/* set3d */	{type_short_int, type_short_int, type_int, type_int, type_unsigned_long_int, type_double},
		/* set4d */	{type_short_int, type_short_int, type_int, type_int, type_int, type_unsigned_long_int, type_double},
		/* settsc */	{type_short_int},
	/* step */
		/* avgh3d */	{type_short_int, type_short_int, type_short_int, type_double},
		/* avgh4d */	{type_short_int, type_short_int, type_short_int, type_double},
		/* checkgt0 */	{type_short_int, type_short_int},
		/* checkgt2L */	{type_short_int, type_short_int},
		/* flips */	{type_short_int, type_short_int, type_short_int},
		/* time */	{type_short_int, type_short_int, type_short_int, type_short_int},
		/* trigs */	{type_short_int, type_short_int, type_short_int, type_unsigned_long_int, type_short_int},
		/* trigt */	{type_short_int, type_short_int, type_short_int, type_double, type_short_int},
		/* vel2d */	{type_short_int, type_short_int, type_short_int, type_short_int},
		/* vel */	{type_short_int, type_short_int, type_short_int, type_short_int},
		/* vel4d */	{type_short_int, type_short_int, type_short_int, type_short_int},
		/* volume */	{type_short_int, type_short_int, type_short_int, type_short_int},
	/* exit / quit */
		/* exit */	{},
		/* quit */	{}
};

