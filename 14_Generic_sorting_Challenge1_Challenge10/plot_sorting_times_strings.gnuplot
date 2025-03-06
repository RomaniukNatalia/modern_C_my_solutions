set terminal png size 1024, 768
set output 'output/sorting_times_strings.png'

# Use a bash command to read the first line of the file and set it as the title
title = system("head -n 1 output/sorting_times_strings.dat")
set title title

set xlabel 'Data Size (N)'
set ylabel 'Time (seconds)'

set logscale x
set logscale y

# Define line styles with custom colors
set style line 1 lc rgb '#FF0000' lt 1 lw 2 pt 7   # Red for N log N
set style line 2 lc rgb '#FFA500' lt 1 lw 2 pt 7  # Orange for qsort Time
set style line 3 lc rgb '#00FF00' lt 1 lw 2 pt 7   # Green for Quicksort Time
set style line 4 lc rgb '#0000FF' lt 1 lw 2 pt 7   # Blue for Mergesort Time

plot 'output/sorting_times_strings.dat' using 1:5 with linespoints linestyle 1 title 'N log N', \
     'output/sorting_times_strings.dat' using 1:2 with linespoints linestyle 2 title 'qsort Time', \
     'output/sorting_times_strings.dat' using 1:3 with linespoints linestyle 3 title 'Quicksort Time', \
     'output/sorting_times_strings.dat' using 1:4 with linespoints linestyle 4 title 'Mergesort Time'
