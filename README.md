# RestaurantPOS

Aplicatie consola in C++17 pentru gestionarea meselor si comenzilor unui restaurant, cu imprimare asincrona in fisiere text.

## Compilare si rulare

```powershell
cmake -S . -B build-mingw -G "MinGW Makefiles"
cmake --build build-mingw
.\build-mingw\pos.exe
```

## Teste automate (CTest)

```powershell
ctest --test-dir build-mingw -V
```

## Comenzi disponibile

- `list-menu` - afiseaza meniul pe categorii
- `list-tables` - afiseaza mesele deschise
- `open-table <id-masa>` - deschide o masa
- `add-item <id-masa> <id-produs> <cantitate> [detalii]` - adauga un produs la comanda
- `show-table <id-masa>` - afiseaza comanda si totalul curent
- `send-order <id-masa>` - trimite comanda la bucatarie/bar (genereaza fisiere in `printers/`)
- `print-receipt <id-masa> <cash|card>` - genereaza nota de plata
- `close-table <id-masa>` - inchide masa
- `exit` - asteapta terminarea imprimarilor si inchide aplicatia

## Fisiere

- `src/` - sursele C++ si headerele
- `tests/` - testul automat si scenariul de testare
- `menu.csv` - meniul incarcat la pornire
- `RestaurantPOS-classes.png` - diagrama de clase