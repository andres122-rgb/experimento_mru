set terminal png size 900,600 enhanced font 'Arial,14'
set output 'grafico_tiro.png'
set xlabel 'Angulo de lanzamiento (grados)'
set ylabel 'Alcance horizontal (m)'
set title 'Tiro Parabolico - Andres Arias - v0=30 m/s - Max alcance en 45 grados'
set grid
set key top right
plot 'alcances.txt' using 1:2 with linespoints pt 7 ps 1.2 lw 2 title 'Alcance vs Angulo'
