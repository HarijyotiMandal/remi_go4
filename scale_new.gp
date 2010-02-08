# scale script for pzr_overlay scaling
# expects datafiles to be saved as Pzr_cut#.dat
# in directories ~/pzr_cuts/<which_cut>/horizontal_cut/
# and ~/pzr_cuts/<which_cut>/radial_cut/
# cut folders must be named cut# (e.g. cut13)
################################################
#              target directory                #
################################################
cut_style="$0"
top_level="/mnt/data0/pflueger"
sub_level="/argon100"
which_cut="/3rd/"
plt_style="$1"
# ----------------------------------------------
single_1=top_level.sub_level."/pzr_cuts".which_cut.cut_style."_cut/cut1/"
single_2=top_level.sub_level."/pzr_cuts".which_cut.cut_style."_cut/cut2/"
single_3=top_level.sub_level."/pzr_cuts".which_cut.cut_style."_cut/cut3/"
double_1=top_level.sub_level."/pzr_cuts".which_cut.cut_style."_cut/cut12/"
double_2=top_level.sub_level."/pzr_cuts".which_cut.cut_style."_cut/cut13/"
double_3=top_level.sub_level."/pzr_cuts".which_cut.cut_style."_cut/cut23/"
triple=top_level.sub_level."/pzr_cuts".which_cut.cut_style."_cut/cut123/"
# ----------------------------------------------
# date extension is YYYYDDMM
if(strstrt("print",plt_style)==1) set term postscript landscape enhanced color 16; set output top_level.sub_level."/pzr_cuts".which_cut.cut_style."20100402.ps"; else if(strstrt("plot",plt_style)==1) set term wxt enhanced
################################################
#            spectrometer voltages             #
################################################
spec1="15V"
spec2="18V"
spec3="23V"
################################################
#                scale factors                 #
################################################
scale_15=2.3
scale_18=1.4
scale_23=1.7

scale_18_15=0.95
scale_15_23=1.1
scale_18_23=0.7

scale_15_18_23=0.65
################################################
#                global styles                 #
################################################
set style data histep
set style fill solid 0.5 noborder
set style line 100 lt 1 lw 1.5 lc rgb "black"
set xrange [*:*]
set yrange [*:*]

if(strstrt("horizontal",cut_style)==1) set xrange [-1.5:1.5]; set xtics -1.5,0.5; set yrange [0:*]; else if(strstrt("radial",cut_style)==1) set xrange [0:180]; set xtics 0,15; set yrange [0:*]


################################################
#          plot - nothing to see here          #
################################################
set title "cut 0"
plot 	single_1."Pzr_cut0.dat" u 1:($$2*scale_15) w boxes ti spec1, \
		single_2."Pzr_cut0.dat" u 1:($$2*scale_18) w boxes ti spec2, \
		single_3."Pzr_cut0.dat" u 1:($$2*scale_23) w boxes ti spec3, \
		double_1."Pzr_cut0.dat" u 1:($$2*scale_18_15) w boxes ti spec1."-".spec2, \
		double_2."Pzr_cut0.dat" u 1:($$2*scale_15_23) w boxes ti spec1."-".spec3, \
		double_3."Pzr_cut0.dat" u 1:($$2*scale_18_23) w boxes ti spec2."-".spec3, \
		triple."Pzr_cut0.dat" u 1:($$2*scale_15_18_23) w boxes ti spec1."-".spec2."-".spec3, \
		"< paste ".single_1."Pzr_cut0.dat ".single_2."Pzr_cut0.dat ".single_3."Pzr_cut0.dat ".double_1."Pzr_cut0.dat ".double_2."Pzr_cut0.dat ".double_3."Pzr_cut0.dat ".triple."Pzr_cut0.dat" u 1:($$2*scale_15 + $$6*scale_18 + $$10*scale_23 + $$14*scale_18_15 + $$18*scale_15_23 + $$22*scale_18_23 + $$26*scale_15_18_23) ls 100 ti "sum"
pause -1
set title "cut 1"
plot 	single_1."Pzr_cut1.dat" u 1:($$2*scale_15) w boxes ti spec1, \
		single_2."Pzr_cut1.dat" u 1:($$2*scale_18) w boxes ti spec2, \
		single_3."Pzr_cut1.dat" u 1:($$2*scale_23) w boxes ti spec3, \
		double_1."Pzr_cut1.dat" u 1:($$2*scale_18_15) w boxes ti spec1."-".spec2, \
		double_2."Pzr_cut1.dat" u 1:($$2*scale_15_23) w boxes ti spec1."-".spec3, \
		double_3."Pzr_cut1.dat" u 1:($$2*scale_18_23) w boxes ti spec2."-".spec3, \
		triple."Pzr_cut1.dat" u 1:($$2*scale_15_18_23) w boxes ti spec1."-".spec2."-".spec3, \
		"< paste ".single_1."Pzr_cut1.dat ".single_2."Pzr_cut1.dat ".single_3."Pzr_cut1.dat ".double_1."Pzr_cut1.dat ".double_2."Pzr_cut1.dat ".double_3."Pzr_cut1.dat ".triple."Pzr_cut1.dat" u 1:($$2*scale_15 + $$6*scale_18 + $$10*scale_23 + $$14*scale_18_15 + $$18*scale_15_23 + $$22*scale_18_23 + $$26*scale_15_18_23) ls 100 ti "sum"
pause -1
set title "cut 2"
plot 	single_1."Pzr_cut2.dat" u 1:($$2*scale_15) w boxes ti spec1, \
		single_2."Pzr_cut2.dat" u 1:($$2*scale_18) w boxes ti spec2, \
		single_3."Pzr_cut2.dat" u 1:($$2*scale_23) w boxes ti spec3, \
		double_1."Pzr_cut2.dat" u 1:($$2*scale_18_15) w boxes ti spec1."-".spec2, \
		double_2."Pzr_cut2.dat" u 1:($$2*scale_15_23) w boxes ti spec1."-".spec3, \
		double_3."Pzr_cut2.dat" u 1:($$2*scale_18_23) w boxes ti spec2."-".spec3, \
		triple."Pzr_cut2.dat" u 1:($$2*scale_15_18_23) w boxes ti spec1."-".spec2."-".spec3, \
		"< paste ".single_1."Pzr_cut2.dat ".single_2."Pzr_cut2.dat ".single_3."Pzr_cut2.dat ".double_1."Pzr_cut2.dat ".double_2."Pzr_cut2.dat ".double_3."Pzr_cut2.dat ".triple."Pzr_cut2.dat" u 1:($$2*scale_15 + $$6*scale_18 + $$10*scale_23 + $$14*scale_18_15 + $$18*scale_15_23 + $$22*scale_18_23 + $$26*scale_15_18_23) ls 100 ti "sum"
pause -1
set title "cut 3"
plot 	single_1."Pzr_cut3.dat" u 1:($$2*scale_15) w boxes ti spec1, \
		single_2."Pzr_cut3.dat" u 1:($$2*scale_18) w boxes ti spec2, \
		single_3."Pzr_cut3.dat" u 1:($$2*scale_23) w boxes ti spec3, \
		double_1."Pzr_cut3.dat" u 1:($$2*scale_18_15) w boxes ti spec1."-".spec2, \
		double_2."Pzr_cut3.dat" u 1:($$2*scale_15_23) w boxes ti spec1."-".spec3, \
		double_3."Pzr_cut3.dat" u 1:($$2*scale_18_23) w boxes ti spec2."-".spec3, \
		triple."Pzr_cut3.dat" u 1:($$2*scale_15_18_23) w boxes ti spec1."-".spec2."-".spec3, \
		"< paste ".single_1."Pzr_cut3.dat ".single_2."Pzr_cut3.dat ".single_3."Pzr_cut3.dat ".double_1."Pzr_cut3.dat ".double_2."Pzr_cut3.dat ".double_3."Pzr_cut3.dat ".triple."Pzr_cut3.dat" u 1:($$2*scale_15 + $$6*scale_18 + $$10*scale_23 + $$14*scale_18_15 + $$18*scale_15_23 + $$22*scale_18_23 + $$26*scale_15_18_23) ls 100 ti "sum"
pause -1
set title "cut 4"
plot 	single_1."Pzr_cut4.dat" u 1:($$2*scale_15) w boxes ti spec1, \
		single_2."Pzr_cut4.dat" u 1:($$2*scale_18) w boxes ti spec2, \
		single_3."Pzr_cut4.dat" u 1:($$2*scale_23) w boxes ti spec3, \
		double_1."Pzr_cut4.dat" u 1:($$2*scale_18_15) w boxes ti spec1."-".spec2, \
		double_2."Pzr_cut4.dat" u 1:($$2*scale_15_23) w boxes ti spec1."-".spec3, \
		double_3."Pzr_cut4.dat" u 1:($$2*scale_18_23) w boxes ti spec2."-".spec3, \
		triple."Pzr_cut4.dat" u 1:($$2*scale_15_18_23) w boxes ti spec1."-".spec2."-".spec3, \
		"< paste ".single_1."Pzr_cut4.dat ".single_2."Pzr_cut4.dat ".single_3."Pzr_cut4.dat ".double_1."Pzr_cut4.dat ".double_2."Pzr_cut4.dat ".double_3."Pzr_cut4.dat ".triple."Pzr_cut4.dat" u 1:($$2*scale_15 + $$6*scale_18 + $$10*scale_23 + $$14*scale_18_15 + $$18*scale_15_23 + $$22*scale_18_23 + $$26*scale_15_18_23) ls 100 ti "sum"

cut_style=""
plt_style=""