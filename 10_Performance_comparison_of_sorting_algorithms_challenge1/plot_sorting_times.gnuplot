set terminal png size 1024, 768
set output 'sorting_times.png'

set title 'Execution Time vs Data Size'
set xlabel 'Data Size (N)'
set ylabel 'Time (seconds)'

set logscale x
set logscale y

plot 'sorting_times.dat' using 1:4 with linespoints title 'N log N', \
     'sorting_times.dat' using 1:2 with linespoints title 'Quicksort Time', \
     'sorting_times.dat' using 1:3 with linespoints title 'Mergesort Time'
