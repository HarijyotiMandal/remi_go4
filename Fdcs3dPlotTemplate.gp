#
# The followings lines are included from the default template
#
reset
# set terminal postscript eps enhanced color size 11cm,11cm 18
set terminal postscript landscape enhanced color
set xrange [-.5:1]
set yrange [-.4:.4]
set zrange [-.5:.75]


set label "x" at 0, graph 0, graph -.05 center
set label "z" at graph -.1, graph 0, graph 0.5

# set size square
# Colour definitions 

# for grid lines
set style line 10000 lt 1 lc rgb "grey80" lw .5 pt 0

set style line 3  linetype -1 linewidth 0.5

# styles for q arrow
set style line 20000 lt 1 lc rgb "black" lw 5 pt 0
set style arrow 1 filled front ls 20000 

# label displaying parameters
# set label 10 at graph 0.6, graph .5, graph 1.05 left front
set label 10 at graph 0, graph .5, graph 1 left front

# label displaying title
set label 20 at graph .85, graph .2, graph 0.08 center front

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