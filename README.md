# OS_T2_V09_Danaboyev

2-topshiriq, 9-variant. Talaba: Danaboyev Islom, 312-24 guruh.

Masala: kiritilgan satrni so'zlarga ajratib, har bir so'zni alohida ajratilgan xotirada `char **` massivga saqlash.

Muhit: Linux / WSL2, GCC, Valgrind.

## Kompilyatsiya va ishga tushirish

```bash
gcc -Wall -Wextra -g -o main main.c
./main
```

## Xotira oqishini tekshirish

```bash
valgrind --leak-check=full ./main
```

Natija `valgrind.txt` faylida: `All heap blocks were freed -- no leaks are possible`.
