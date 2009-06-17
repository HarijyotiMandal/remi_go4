#
# The followings lines are included from the default template
#
reset
set terminal postscript landscape enhanced color
# set xlabel "Emission angle of second electron"
# set ylabel "Arb. units"
# set xrange [0:360]
# set xtics 60
# set mxtics 6

# Colour definitions 

# for grid lines
set style line 10000 lt 1 lc rgb "white" lw .5 pt 0

set style line 3  linetype -1 linewidth 0.5

# style of the boxes marking the non-accepted areas
set style rectangle back fc rgb "grey90" fs solid noborder

# styles for q arrow
set style line 20000 lt 1 lc rgb "black" lw 5 pt 0
set style arrow 1 filled front ls 20000 

# label displaying ion parameters
set label 10 at graph .5, graph .965 center front

set mapping spherical
set angles degree

unset colorbox
unset key
unset tics

set pm3d depthorder hidden3d 3

set arrow from 0,0,-.5 to 0,0,0 arrowstyle 1

#
# END of default template
#