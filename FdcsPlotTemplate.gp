#
# The followings lines are included from the default template
#
set style line 0001 lt 1 lc rgb "grey90" lw 0.5
set grid ls 0001
set xlabel "Emission angle of second electron [{/Symbol \\260}]"
set ylabel "FDCS [arb. units]"
set xrange [0:360]
set yrange [0:*]
set xtics 60
set mxtics 6

set style line 10000 lt 1 lc rgb "black" lw .5 pt 7
set style line 010 lt 1 lc rgb "red" lw 1 pt 7

# style of the boxes marking the non-accepted areas
set style rectangle back fc rgb "grey90" fs solid noborder

# styles for q arrow
set style line 20000 lt 1 lc rgb "black" lw 5 pt 0
set style arrow 1 filled front ls 20000 

# label displaying ion parameters
set label 10 at graph .5, graph .965 center front
#
# END of default template
#