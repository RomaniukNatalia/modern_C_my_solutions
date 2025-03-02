# Set the output to a PNG file
set terminal png size 1024, 768
set output 'newton_method_x3_3x_1.png'

# Set the title and labels
set title 'Newton's Method Demonstration for f(x) = x^3 - 3x + 1'
set xlabel 'x'
set ylabel 'y'

# Plot the function f(x)
f(x) = x**3 - 3*x + 1

# Define the numerical derivative function
df(x) = 3*x**2 - 3

# Define the approximation (Newton's Method)
xn(x) = x - f(x) / df(x)

# Plot the tangent line f(x) at different points
tangent_line(x0, x) = f(x0) + df(x0) * (x - x0)

# Zero points of the function
root1 = -1.87938524157
root2 = 0.34729635533
root3 = 1.53208888624

# Plot settings
set xrange [-3:4]
set yrange [-10:15]
set grid

# Plot the function, tangent lines, and zero points
plot f(x) title 'f(x) = x^3 - 3x + 1' lw 3, \
     tangent_line(2.0, x) title 'Tangent line y=f(x0)+df(x0)*(x-x0) at x0=2.0' lt 1 lc rgb 'red', \
     tangent_line(xn(2.0), x) title 'Tangent line y=f(x1)+df(x1)*(x-x1) at x1=x0-f(x0)/df(x0)' lt 2 lc rgb 'blue', \
     tangent_line(xn(xn(2.0)), x) title 'Tangent line y=f(x2)+df(x2)*(x-x2) at x2=x1-f(x1)/df(x1)' lt 3 lc rgb 'green', \
     tangent_line(xn(xn(xn(2.0))), x) title 'Tangent line y=f(x3)+df(x3)*(x-x3) at x3=x2-f(x2)/df(x2)' lt 4 lc rgb 'black', \
     tangent_line(0.8, x) title 'Tangent line y=f(x0)+df(x0)*(x-x0) at x0=0.8' lt 1 lc rgb 'red', \
     tangent_line(xn(0.8), x) title 'Tangent line y=f(x1)+df(x1)*(x-x1) at x1=x0-f(x0)/df(x0)' lt 2 lc rgb 'blue', \
     tangent_line(xn(xn(0.8)), x) title 'Tangent line y=f(x2)+df(x2)*(x-x2) at x2=x1-f(x1)/df(x1)' lt 3 lc rgb 'green', \
     tangent_line(xn(xn(xn(0.8))), x) title 'Tangent line y=f(x3)+df(x3)*(x-x3) at x3=x2-f(x2)/df(x2)' lt 4 lc rgb 'black', \
     tangent_line(-1.5, x) title 'Tangent line y=f(x0)+df(x0)*(x-x0) at x0=-1.5' lt 1 lc rgb 'red', \
     tangent_line(xn(-1.5), x) title 'Tangent line y=f(x1)+df(x1)*(x-x1) at x1=x0-f(x0)/df(x0)' lt 2 lc rgb 'blue', \
     tangent_line(xn(xn(-1.5)), x) title 'Tangent line y=f(x2)+df(x2)*(x-x2) at x2=x1-f(x1)/df(x1)' lt 3 lc rgb 'green', \
     tangent_line(xn(xn(xn(-1.5))), x) title 'Tangent line y=f(x3)+df(x3)*(x-x3) at x3=x2-f(x2)/df(x2)' lt 4 lc rgb 'black', \
     '-' title 'Zeros of f(x)' with points pt 7 ps 2 lc rgb 'red'

# Add the zero points of the function
-1.87938524157 0.0
0.34729635533 0.0
1.53208888624 0.0
