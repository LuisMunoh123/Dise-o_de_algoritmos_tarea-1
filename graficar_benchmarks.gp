set datafile separator ","
set key outside
set grid
set term pngcairo size 1200,800

# ========= ordenamientos: mejor caso =========
set output "plots/ordenamientos_mejor.png"
set title "benchmark de ordenamientos - mejor caso"
set xlabel "tamano de entrada (n)"
set ylabel "tiempo promedio (ms)"

plot \
"< awk -F, 'NR>1 && $1==\"bubble\" && $2==\"mejor\" {s[$3]+=$5; c[$3]++} END {for (n in s) print n \",\" s[n]/c[n]}' db/benchmark_ordenamientos.csv | sort -t, -k1,1n" using 1:2 with linespoints title "bubble", \
"< awk -F, 'NR>1 && $1==\"insertion\" && $2==\"mejor\" {s[$3]+=$5; c[$3]++} END {for (n in s) print n \",\" s[n]/c[n]}' db/benchmark_ordenamientos.csv | sort -t, -k1,1n" using 1:2 with linespoints title "insertion", \
"< awk -F, 'NR>1 && $1==\"selection\" && $2==\"mejor\" {s[$3]+=$5; c[$3]++} END {for (n in s) print n \",\" s[n]/c[n]}' db/benchmark_ordenamientos.csv | sort -t, -k1,1n" using 1:2 with linespoints title "selection", \
"< awk -F, 'NR>1 && $1==\"cocktail\" && $2==\"mejor\" {s[$3]+=$5; c[$3]++} END {for (n in s) print n \",\" s[n]/c[n]}' db/benchmark_ordenamientos.csv | sort -t, -k1,1n" using 1:2 with linespoints title "cocktail"

# ========= ordenamientos: promedio =========
set output "plots/ordenamientos_promedio.png"
set title "benchmark de ordenamientos - caso promedio"
set xlabel "tamano de entrada (n)"
set ylabel "tiempo promedio (ms)"

plot \
"< awk -F, 'NR>1 && $1==\"bubble\" && $2==\"promedio\" {s[$3]+=$5; c[$3]++} END {for (n in s) print n \",\" s[n]/c[n]}' db/benchmark_ordenamientos.csv | sort -t, -k1,1n" using 1:2 with linespoints title "bubble", \
"< awk -F, 'NR>1 && $1==\"insertion\" && $2==\"promedio\" {s[$3]+=$5; c[$3]++} END {for (n in s) print n \",\" s[n]/c[n]}' db/benchmark_ordenamientos.csv | sort -t, -k1,1n" using 1:2 with linespoints title "insertion", \
"< awk -F, 'NR>1 && $1==\"selection\" && $2==\"promedio\" {s[$3]+=$5; c[$3]++} END {for (n in s) print n \",\" s[n]/c[n]}' db/benchmark_ordenamientos.csv | sort -t, -k1,1n" using 1:2 with linespoints title "selection", \
"< awk -F, 'NR>1 && $1==\"cocktail\" && $2==\"promedio\" {s[$3]+=$5; c[$3]++} END {for (n in s) print n \",\" s[n]/c[n]}' db/benchmark_ordenamientos.csv | sort -t, -k1,1n" using 1:2 with linespoints title "cocktail"

# ========= ordenamientos: peor caso =========
set output "plots/ordenamientos_peor.png"
set title "benchmark de ordenamientos - peor caso"
set xlabel "tamano de entrada (n)"
set ylabel "tiempo promedio (ms)"

plot \
"< awk -F, 'NR>1 && $1==\"bubble\" && $2==\"peor\" {s[$3]+=$5; c[$3]++} END {for (n in s) print n \",\" s[n]/c[n]}' db/benchmark_ordenamientos.csv | sort -t, -k1,1n" using 1:2 with linespoints title "bubble", \
"< awk -F, 'NR>1 && $1==\"insertion\" && $2==\"peor\" {s[$3]+=$5; c[$3]++} END {for (n in s) print n \",\" s[n]/c[n]}' db/benchmark_ordenamientos.csv | sort -t, -k1,1n" using 1:2 with linespoints title "insertion", \
"< awk -F, 'NR>1 && $1==\"selection\" && $2==\"peor\" {s[$3]+=$5; c[$3]++} END {for (n in s) print n \",\" s[n]/c[n]}' db/benchmark_ordenamientos.csv | sort -t, -k1,1n" using 1:2 with linespoints title "selection", \
"< awk -F, 'NR>1 && $1==\"cocktail\" && $2==\"peor\" {s[$3]+=$5; c[$3]++} END {for (n in s) print n \",\" s[n]/c[n]}' db/benchmark_ordenamientos.csv | sort -t, -k1,1n" using 1:2 with linespoints title "cocktail"

# ========= busquedas =========
set output "plots/busquedas_peor_caso.png"
set title "benchmark de busquedas - peor caso"
set xlabel "tamano de entrada (n)"
set ylabel "tiempo promedio (ms)"

plot \
"< awk -F, 'NR>1 && $1==\"secuencial\" {s[$3]+=$5; c[$3]++} END {for (n in s) print n \",\" s[n]/c[n]}' db/benchmark_busquedas.csv | sort -t, -k1,1n" using 1:2 with linespoints title "secuencial", \
"< awk -F, 'NR>1 && $1==\"binaria_iterativa\" {s[$3]+=$5; c[$3]++} END {for (n in s) print n \",\" s[n]/c[n]}' db/benchmark_busquedas.csv | sort -t, -k1,1n" using 1:2 with linespoints title "binaria iterativa"

unset output
print "graficos generados en plots/"
