#
# The followings lines are included from the default template
#
reset
set terminal postscript landscape enhanced color
set grid
set xlabel "Emission angle of second electron"
set ylabel "Arb. units"
set xrange [0:360]
set xtics 60
set mxtics 6

# Colour definitions 

# for average data
set style line 10000 lt 1 lc rgb "black" lw 2 pt 0

# large set of styles available for plotting aligned and oriented data, 
# the first two digits of the style tag are referring to a colour, 
# where adjacent numbers should always give good contrast. 
# The third digit selects the line-style
set style line 010 lt 1 lc rgb "red" lw 3 pt 0
set style line 020 lt 1 lc rgb "blue" lw 3 pt 0
set style line 030 lt 1 lc rgb "forest-green" lw 3 pt 0
set style line 040 lt 1 lc rgb "dark-cyan" lw 3 pt 0
set style line 050 lt 1 lc rgb "dark-salmon" lw 3 pt 0
set style line 060 lt 1 lc rgb "dark-goldenrod" lw 3 pt 0
set style line 070 lt 1 lc rgb "spring-green" lw 3 pt 0
set style line 080 lt 1 lc rgb "navy" lw 3 pt 0
set style line 090 lt 1 lc rgb "brown" lw 3 pt 0
set style line 100 lt 1 lc rgb "gray60" lw 3 pt 0
set style line 110 lt 1 lc rgb "pink" lw 3 pt 0
set style line 120 lt 1 lc rgb "gold" lw 3 pt 0

set style line 011 lt 2 lc rgb "red" lw 3 pt 0
set style line 021 lt 2 lc rgb "blue" lw 3 pt 0
set style line 031 lt 2 lc rgb "forest-green" lw 3 pt 0
set style line 041 lt 2 lc rgb "dark-cyan" lw 3 pt 0
set style line 051 lt 2 lc rgb "dark-salmon" lw 3 pt 0
set style line 061 lt 2 lc rgb "dark-goldenrod" lw 3 pt 0
set style line 071 lt 2 lc rgb "spring-green" lw 3 pt 0
set style line 081 lt 2 lc rgb "navy" lw 3 pt 0
set style line 091 lt 2 lc rgb "brown" lw 3 pt 0
set style line 101 lt 2 lc rgb "gray60" lw 3 pt 0
set style line 111 lt 2 lc rgb "pink" lw 3 pt 0
set style line 121 lt 2 lc rgb "gold" lw 3 pt 0

set style line 012 lt 5 lc rgb "red" lw 3 pt 0
set style line 022 lt 5 lc rgb "blue" lw 3 pt 0
set style line 032 lt 5 lc rgb "forest-green" lw 3 pt 0
set style line 042 lt 5 lc rgb "dark-cyan" lw 3 pt 0
set style line 052 lt 5 lc rgb "dark-salmon" lw 3 pt 0
set style line 062 lt 5 lc rgb "dark-goldenrod" lw 3 pt 0
set style line 072 lt 5 lc rgb "spring-green" lw 3 pt 0
set style line 082 lt 5 lc rgb "navy" lw 3 pt 0
set style line 092 lt 5 lc rgb "brown" lw 3 pt 0
set style line 102 lt 5 lc rgb "gray60" lw 3 pt 0
set style line 112 lt 5 lc rgb "pink" lw 3 pt 0
set style line 122 lt 5 lc rgb "gold" lw 3 pt 0

set style line 013 lt 4 lc rgb "red" lw 3 pt 0
set style line 023 lt 4 lc rgb "blue" lw 3 pt 0
set style line 033 lt 4 lc rgb "forest-green" lw 3 pt 0
set style line 043 lt 4 lc rgb "dark-cyan" lw 3 pt 0
set style line 053 lt 4 lc rgb "dark-salmon" lw 3 pt 0
set style line 063 lt 4 lc rgb "dark-goldenrod" lw 3 pt 0
set style line 073 lt 4 lc rgb "spring-green" lw 3 pt 0
set style line 083 lt 4 lc rgb "navy" lw 3 pt 0
set style line 093 lt 4 lc rgb "brown" lw 3 pt 0
set style line 103 lt 4 lc rgb "gray60" lw 3 pt 0
set style line 113 lt 4 lc rgb "pink" lw 3 pt 0
set style line 123 lt 4 lc rgb "gold" lw 3 pt 0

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