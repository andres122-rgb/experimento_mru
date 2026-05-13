set terminal png size 900,600 enhanced font "Arial,14"
set output "grafico_mejorado.png"
set xlabel "Tiempo (s)"
set ylabel "Posicion (m)"
set title "MRU - Integrantes: Andres Arias - Velocidad: 3.00 m/s"
set grid
set key top left
plot "datos_mru.txt" using 1:2 with points pt 7 ps 1.5 title "Datos experimentales", 3.0*x + 5.0 with lines lw 3 title "Ajuste: pos = 3.00*t + 5.00"