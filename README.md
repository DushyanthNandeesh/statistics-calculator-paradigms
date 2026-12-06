# Statistics Calculator Paradigms

Calculates mean, median and all modes. If all values have equal frequency, all distinct values are returned as modes. Use decimal integers within the signed 32-bit range for comparable behavior.

## Run

```sh
gcc -std=c11 -Wall -Wextra statistics.c -o statistics_c
./statistics_c 1 2 2 3 4 4
ocaml statistics.ml 1 2 2 3 4 4
python3 statistics_calculator.py 1 2 2 3 4 4
```

Expected mean 2.67, median 2.50, modes 2 and 4.
