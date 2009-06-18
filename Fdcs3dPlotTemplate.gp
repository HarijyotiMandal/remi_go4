#
# The followings lines are included from the default template
#
reset
set terminal postscript landscape enhanced color
set xrange [-.5:1]
set yrange [-.4:.4]
set zrange [-.5:.7]

# Colour definitions 

# for grid lines
set style line 10000 lt 1 lc rgb "white" lw .5 pt 0

set style line 3  linetype -1 linewidth 0.5

# style of the boxes marking the non-accepted areas
set style rectangle back fc rgb "grey90" fs solid noborder

# styles for q arrow
set style line 20000 lt 1 lc rgb "black" lw 5 pt 0
set style arrow 1 filled front ls 20000 

# label displaying parameters
set label 10 at graph 0, graph .5, graph 1 left front
set mapping spherical
set angles degree

unset colorbox
unset key
unset tics

set pm3d depthorder hidden3d 10000

set arrow from 0,0,-.5 to 0,0,0 arrowstyle 1
set label "p_{0}" at .03,0,-.46 front

#
# END of default template
#