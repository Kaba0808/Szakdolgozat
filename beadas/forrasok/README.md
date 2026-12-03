# Szakdolgozat – elektronikus melléklet

**Lightweight kriptográfiai algoritmusok teljesítményelemzése erőforrás-korlátozott rendszerekre**
Kárász Barna Kristóf, mérnökinformatikus BSc, SZTE TTIK, 2026
Témavezető: Dr. Békési József

A mellékletben a mérőprogram, a felhasznált referenciakódok eredeti fájljai, a mérési naplók, a kiértékelő szkriptek és az ábrák vannak. Ezekből a dolgozat minden mért értéke és ábrája újra előállítható.

## Mappák

| Mappa | Tartalom |
|---|---|
| `firmware/` | Az STM32CubeIDE-projekt forrásai (NUCLEO-L432KC, STM32L432KC, 80 MHz). A HAL-könyvtár (`Drivers/`) nincs benne, a `Projekt.ioc`-ból a CubeIDE újragenerálja. |
| `firmware/Src/main.c` | A mérőkeret (saját munka): önellenőrzés hivatalos tesztvektorokkal, ECB-ciklusok, DWT-ciklusmérés, ismétlés, medián, kiírás soros porton. |
| `firmware/Src/rijndael.c`, `speck.c`, `lea.c`, `ascon_aead128.c` | A mért algoritmusok referenciakódja (AES: rijndael-alg-fst v3.0, SPECK: NSA Implementation Guide v1.1, LEA: KISA v1.3, Ascon-AEAD128: ascon-c `asconaead128/bi32`). A fájlok eleje leírja a forrást és az átvételkor tett változtatásokat. |
| `firmware/Src/aes.c` | tiny-AES-c, csak összevetéshez. |
| `referencia_eredeti/` | A KISA LEA-csomag és az ascon-c könyvtár felhasznált eredeti fájljai a licencekkel, valamint az Ascon hivatalos KAT-fájlja. |
| `meresek/` | A hat optimalizációs szint mérési naplója (`meres-O0.csv` … `meres-Oz.csv`), a kódméret és a veremigény (`memoria.csv`), és az összesített mediánok (`osszesito_median.csv`). |
| `szkriptek/` | `memoria.py`: flash- és veremigény a linker térképfájljából és a GCC hívási gráfjából. `graphics.py`: az ábrák és az összesítő táblázat a naplókból. |
| `abrak/` | A dolgozat 7 ábrája PDF-ben és PNG-ben. |
| `dolgozat/` | A dolgozat LaTeX-forrása és ábrái. |

## A mérés menete

1. A projekt megnyitása STM32CubeIDE-ben, az optimalizációs szint beállítása (Project Properties → C/C++ Build → Settings → Optimization), majd *Clean* és *Build*.
2. `py memoria.py Debug -O3` (a beállított szinttel): a flash- és veremigény hozzáadása a `memoria.csv`-hez.
3. Tera Termben naplózás indítása (File → Log) a kártya virtuális COM-portjáról (USART2, 115 200 baud, 8N1) `meres-<szint>.csv` néven, a program feltöltése, majd a kártya RESET gombjának megnyomása. A futás végét a „Meres befejezve” sor jelzi. A napló a feltöltés után induló, a RESET-tel megszakított futás elejét is tartalmazhatja; a `graphics.py` mindig az utolsó teljes futást olvassa be.
4. A napló elején ellenőrizni kell az `Onellenorzes: MINDEN OK` sort.
5. Mind a hat szint után: `py graphics.py` a naplók mappájából. Az ábrák és az `osszesito_median.csv` az `abrak/` mappába kerülnek.

Szükséges: STM32CubeIDE (GCC 14.3.1), Python 3 és matplotlib.
