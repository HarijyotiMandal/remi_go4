#
# The followings lines are included from the default template
#
set terminal postscript enhanced landscape color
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
set style line 020 lt 1 lc rgb "blue" lw 1 pt 7
set style line 030 lt 1 lc rgb "forest-green" lw 1 pt 7
set style line 040 lt 1 lc rgb "cyan" lw 1 pt 7
set style line 050 lt 1 lc rgb "salmon" lw 1 pt 7
set style line 060 lt 1 lc rgb "goldenrod" lw 1 pt 7
set style line 070 lt 1 lc rgb "turquoise" lw 1 pt 7
set style line 080 lt 1 lc rgb "salmon" lw 1 pt 7
set style line 090 lt 1 lc rgb "brown" lw 1 pt 7
set style line 100 lt 1 lc rgb "magenta" lw 1 pt 7
set style line 110 lt 1 lc rgb "pink" lw 1 pt 7
set style line 120 lt 1 lc rgb "gold" lw 1 pt 7

set style line 011 lt 1 lc rgb "light-red" lw 1 pt 7
set style line 021 lt 1 lc rgb "light-blue" lw 1 pt 7
set style line 031 lt 1 lc rgb "light-green" lw 1 pt 7
set style line 041 lt 1 lc rgb "light-cyan" lw 1 pt 7
set style line 051 lt 1 lc rgb "light-salmon" lw 1 pt 7
set style line 061 lt 1 lc rgb "light-goldenrod" lw 1 pt 7
set style line 071 lt 1 lc rgb "plum" lw 1 pt 7
set style line 081 lt 1 lc rgb "light-salmon" lw 1 pt 7
set style line 091 lt 1 lc rgb "khaki" lw 1 pt 7
set style line 101 lt 1 lc rgb "gray60" lw 1 pt 7
set style line 111 lt 1 lc rgb "light-pink" lw 1 pt 7
set style line 121 lt 1 lc rgb "light-goldenrod" lw 1 pt 7

set style line 012 lt 1 lc rgb "dark-red" lw 1 pt 7
set style line 022 lt 1 lc rgb "dark-blue" lw 1 pt 7
set style line 032 lt 1 lc rgb "dark-green" lw 1 pt 7
set style line 042 lt 1 lc rgb "dark-cyan" lw 1 pt 7
set style line 052 lt 1 lc rgb "dark-salmon" lw 1 pt 7
set style line 062 lt 1 lc rgb "dark-goldenrod" lw 1 pt 7
set style line 072 lt 1 lc rgb "purple" lw 1 pt 7
set style line 082 lt 1 lc rgb "dark-salmon" lw 1 pt 7
set style line 092 lt 1 lc rgb "brown" lw 1 pt 7
set style line 102 lt 1 lc rgb "gray90" lw 1 pt 7
set style line 112 lt 1 lc rgb "dark-pink" lw 1 pt 7
set style line 122 lt 1 lc rgb "dark-orange" lw 1 pt 7

set style line 013 lt 1 lc rgb "red" lw 1 pt 7
set style line 023 lt 1 lc rgb "blue" lw 1 pt 7
set style line 033 lt 1 lc rgb "forest-green" lw 1 pt 7
set style line 043 lt 1 lc rgb "dark-cyan" lw 1 pt 7
set style line 053 lt 1 lc rgb "dark-salmon" lw 1 pt 7
set style line 063 lt 1 lc rgb "dark-goldenrod" lw 1 pt 7
set style line 073 lt 1 lc rgb "spring-green" lw 1 pt 7
set style line 083 lt 1 lc rgb "navy" lw 1 pt 7
set style line 093 lt 1 lc rgb "brown" lw 1 pt 7
set style line 103 lt 1 lc rgb "gray60" lw 1 pt 7
set style line 113 lt 1 lc rgb "pink" lw 1 pt 7
set style line 123 lt 1 lc rgb "gold" lw 1 pt 7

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