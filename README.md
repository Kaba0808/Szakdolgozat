# Szakdolgozat – elektronikus melléklet

**Lightweight kriptográfiai algoritmusok teljesítményelemzése erőforrás-korlátozott rendszerekre**
Kárász Barna Kristóf, mérnökinformatikus BSc, SZTE TTIK, 2026
Témavezető: Dr. Békési József

A mellékletben a mérőprogram, a felhasznált referenciakódok eredeti fájljai, a mérési naplók, a kiértékelő szkriptek és az ábrák vannak. Ezekből a dolgozat minden mért értéke és ábrája újra előállítható.

## Mappák

| Mappa | Tartalom |
|---|---|
| (gyökér) | `Szakdolgozat_Karasz_Barna_Kristof_TTIK.pdf`: a dolgozat végleges PDF-változata. |
| `firmware/` | Az STM32CubeIDE-projekt forrásai (NUCLEO-L432KC, STM32L432KC, 80 MHz). A HAL-könyvtár (`Drivers/`) nincs benne, a `Projekt.ioc`-ból a CubeIDE újragenerálja. |
| `firmware/Src/main.c` | A mérőkeret (saját munka): önellenőrzés hivatalos tesztvektorokkal, ECB-ciklusok, DWT-ciklusmérés, ismétlés, medián, kiírás soros porton. |
| `firmware/Src/rijndael.c`, `speck.c`, `lea.c`, `ascon_aead128.c` | A mért algoritmusok referenciakódja (AES: rijndael-alg-fst v3.0, SPECK: NSA Implementation Guide v1.1, LEA: KISA v1.3, Ascon-AEAD128: ascon-c `asconaead128/bi32`). A fájlok eleje leírja a forrást és az átvételkor tett változtatásokat. |
| `firmware/Src/aes.c` | tiny-AES-c, csak összevetéshez. |
| `referencia_eredeti/` | A felhasznált referenciakódok eredeti fájljai a licencekkel és a forrásmegjelöléssel (`FORRAS.txt`): KISA LEA v1.3, ascon-c `asconaead128/bi32` (az Ascon hivatalos KAT-fájljával), `rijndael-alg-fst.c` v3.0 (FreeBSD), tiny-AES-c, valamint a SPECK-kódot tartalmazó NSA Implementation Guide v1.1 (PDF). |
| `meresek/` | A hat optimalizációs szint mérési naplója (`meres-O0.csv` … `meres-Oz.csv`), a kódméret és a veremigény (`memoria.csv`), és az összesített mediánok (`osszesito_median.csv`). |
| `szkriptek/` | `memoria.py`: flash- és veremigény a linker térképfájljából és a GCC hívási gráfjából. `graphics.py`: az ábrák és az összesítő táblázat a naplókból. |
| `abrak/` | A dolgozat 7 ábrája PDF-ben és PNG-ben. |
| `dolgozat/` | A dolgozat LaTeX-forrása és ábrái. |

## A mérés menete

1. A projekt megnyitása STM32CubeIDE-ben, az optimalizációs szint beállítása (Project Properties → C/C++ Build → Settings → Optimization), majd *Clean* és *Build*. Mind a hat szintet a **Debug** konfigurációban kell fordítani, csak az optimalizációs szintet átállítva: ebben van beállítva a mérésekhez használt `-fno-strict-aliasing` és a veremelemzéshez szükséges `-fcallgraph-info=su` kapcsoló, a Release konfigurációban nincsenek.
2. `py memoria.py <build mappa> <szint>`, például `py ..\szkriptek\memoria.py <projekt>\Debug -O3` a `meresek/` mappából: a flash- és veremigény hozzáadása a `memoria.csv`-hez. A szkript a `memoria.csv`-t abba a mappába írja, ahonnan indították, a `graphics.py` pedig a naplók mellett keresi, ezért érdemes a naplók mappájából futtatni.
3. Tera Termben naplózás indítása (File → Log) a kártya virtuális COM-portjáról (USART2, 115 200 baud, 8N1) `meres-<szint>.csv` néven, a program feltöltése, majd a kártya RESET gombjának megnyomása. A futás végét a „Meres befejezve” sor jelzi. A napló a feltöltés után induló, a RESET-tel megszakított futás elejét is tartalmazhatja; a `graphics.py` mindig az utolsó teljes futást olvassa be.
4. A napló elején ellenőrizni kell az `Onellenorzes: MINDEN OK` sort.
5. Mind a hat szint után a naplók mappájából: `py ..\szkriptek\graphics.py`. Az ábrák és az `osszesito_median.csv` a futtatás helyén létrejövő `abrak/` mappába kerülnek (itt `meresek/abrak/`). A mellékletben az ábrák a felső szintű `abrak/`, az összesítő a `meresek/` mappában van.

Szükséges: STM32CubeIDE (GCC 14.3.1), Python 3 és matplotlib.
