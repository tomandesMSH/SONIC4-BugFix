# Průzkum exe

Sonic the Hedgehog 4: Episode I, Steam, AppID 202530. Stav k 28. 12. 2026.
Pracovalo se na kopii hry mimo repo.

## Exe a ochrana

Ani jedno exe není chráněné: nemají sekci SteamStub (`.bind`), importy jsou čitelné
a entropie sekcí je běžná. Nic se tedy neobcházelo.

| Soubor | Velikost | SHA-256 |
|---|---:|---|
| `Sonic_vis.exe` | 2041856 B | `0F3E88A21F6AF4B977B1825E1DAD1B25086737A969DEF1EE03094A2A40C9AF2B` |
| `Sonic_xp.exe` | 2041344 B | `4E178743FC7F8AFB991E87F601AE840FB9DF5FC94CD827538657989CA6A5F2C6` |

Obě jsou 32bitová s preferovanou adresou `0x400000` a zapnutým ASLR. Adresy níže se vztahují
k preferované adrese, mod k nim za běhu přičítá skutečný posun.

## Adresy

Adresy pro `Sonic_vis.exe` jsou ověřené v disassembly. Pro `Sonic_xp.exe` byly nalezené
přesnou shodou kódu po zamaskování adres.

| Co | Sonic_vis | Sonic_xp |
|---|---|---|
| Tabulka parametrů, 7 řádků po `0x68` | `580DB0` | `580DA0` |
| Rozcestník pohybu | `4EB7C0` | `4EB680` |
| Pohyb na zemi, volání | `4E9370`, `4EB806` | `4E9230`, `4EB6C6` |
| Pohyb ve vzduchu, volání | `4E8B80`, `4EB840` | `4E8A40`, `4EB700` |
| Kutálení, volání | `4E8420`, `4EB89E` | `4E82E0`, `4EB75E` |
| Zpracování vstupu, skok na něj | `4EBF80`, `4EC211` | `4EBE40`, `4EC0D1` |
| Kontrola homingu, volání | `4E7250`, `4EC07E` | `4E7110`, `4EBF3E` |
| Začátek pádu | `4EAD70` | `4EAC30` |
| Odkazy na začátek pádu v tabulkách stavů | `580278`, `5803A0` | `580268`, `580390` |
| Rychlost homingu (double 61440,0) | `594918` | `594908` |
| Držení doprava, doleva | `4F18E0`, `4F1940` | `4F17B0`, `4F1810` |
| Změna animace, zapnutí útoku | `4F2650`, `4F38B0` | `4F2520`, `4F3780` |
| Zobrazení snímku, jeho jediné volání | `452A60`, `4AEBBB` | `452A60`, `4AEAFB` |
| Ukazatel na `IDirect3DDevice9` | `5CFF3C` | `5CFF3C` |

Jen v `Sonic_vis.exe` a jen pro orientaci, mod je nepoužívá: posun objektu se svahem
a gravitací `4B4E80`, začátek skoku `4ECA80`, začátek homingu `4EC950`, začátek air dashe
`4EC740`, let homingu `4EA880`, nastavení parametrů `4F1BE0`, ukazatel na hráče `64FB04`.

## Hodnoty

Pevná řádová čárka, 4096 = 1 pixel za snímek, 60 snímků za sekundu. Řádek 0, běžný Sonic:

| Vlastnost | Hodnota | V pixelech |
|---|---:|---:|
| Zrychlení na zemi | 145 | 0,035 |
| Maximum běhu | 36864 | 9,0 |
| Tření i brzdění na zemi | 1024 | 0,25 |
| Maximum kutálení | 40960 | 10,0 |
| Tření při kutálení | 128 | 0,031 |
| Svah při běhu | 192 | 0,047 |
| Maximum ze svahu | 53248 | 13,0 |
| Svah při kutálení | 640 | 0,156 |
| Síla skoku | 23130 | 5,647 |
| Gravitace | 680 | 0,166 |
| Maximum pádu | 61440 | 15,0 |
| Zrychlení ve vzduchu | 256 | 0,0625 |
| Maximum ve vzduchu | 36864 | 9,0 |
| Brzdění ve vzduchu | 2048 | 0,5 |
| Rychlost homingu | 61440 | 15,0 |

## Proč se hra hýbe jinak než na Mega Drive

- **Vzduch:** bez drženého směru ubírá 0,5 za snímek, takže Sonic z plné rychlosti
  zastaví za 18 snímků. Na Mega Drive neubírá nic.
- **Země:** jedna hodnota slouží pro tření i pro brzdění opačným směrem.
- **Strop:** rychlost nad maximem se ořízne.
- **Kutálení:** bez drženého směru se tření zdvojnásobí a svah působí stejně nahoru i dolů.
- **Pád z hrany:** při skutálení se koule změní na běžný pád.

## Reference

Jména a logika se porovnávaly s veřejnou dekompilací verze pro Windows Phone 7
(`WanKerr/Sonic4Episode1`, commit `c28b534`). Řádky 0 až 4 tabulky mají v PC verzi bitově
stejné hodnoty. Řádky 5 a 6, důlní vozík, se liší. Kód z dekompilace v repu není.

## Jistota

| Zjištění | Jistota |
|---|---|
| Exe není chráněné | jistá |
| Adresy v `Sonic_vis.exe` | jistá, disassembly a běh hry |
| Adresy v `Sonic_xp.exe` | vysoká, shoda kódu, hra se spustila a patch se zapnul, v levelu nezkoušeno |
| Hodnoty v tabulce | jistá, přečtené z exe i z paměti |
| Dosah homingu 192 px a zorný úhel asi 80° | střední, z verze WP7 |

## Sonic4_ModLoader

Vyzkoušeno s verzí v0.5.3 (přibalený AliceModLoader jako `d3d9.dll`): obě DLL se načetly,
patch, overlay i hraní fungovaly. Zkoušelo se s jeho výchozím nastavením, bez dalších modů.

AliceModLoader u Episode 1 nenačítá DLL mody, v jeho kódu je pro ni `skipCodeModules = true`.
Mod se proto načítá sám jako `dinput8.dll`. Hra z této knihovny používá jedinou funkci.
