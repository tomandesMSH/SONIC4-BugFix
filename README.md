# Sonic 4 Physics Fix

Mod pro **Sonic the Hedgehog 4: Episode I** (Steam, PC), který přibližuje pohyb hrám
z Mega Drive. Upravuje jen paměť běžící hry, její soubory nemění.

## Co mění

- **Setrvačnost:** Sonic po puštění směru nezastaví hned, hlavně ve vzduchu.
- **Kutálení:** ze svahu nabírá rychlost.
- **Běh z kopce:** svah zrychluje víc než v původní hře.
- **Koule z rampy:** když se skutálí z hrany, zůstane v kouli.
- **Homing attack:** normální, slabší, nebo vypnutý. Air dash jde vypnout zvlášť.

Každá úprava má v configu vlastní vypínač.

## Instalace

1. Stáhni zip z [Releases](https://github.com/tomandesMSH/SONIC4-BugFix/releases).
2. Zkopíruj `dinput8.dll` a `S4PhysicsFix.ini` do složky hry vedle `Sonic_vis.exe`.
3. Spusť hru.

Odinstalace: oba soubory smaž, případně i `S4PhysicsFix.log`.

## Ovládání

| Klávesa | Funkce |
|---|---|
| F8 | overlay s rychlostí a stavem |
| F9 | znovu načte `S4PhysicsFix.ini` |

Klávesy i všechny hodnoty se mění v `S4PhysicsFix.ini`, popis je přímo v něm.

## Podporované verze

Mod zná obě exe ze Steamu, `Sonic_vis.exe` i `Sonic_xp.exe`. Verzi pozná podle SHA-256
a před zápisem ještě zkontroluje obsah paměti. **Na neznámé verzi nic nezmění** a zapíše to
do `S4PhysicsFix.log`.

Funguje spolu se [Sonic4_ModLoader](https://github.com/OSA413/Sonic4_ModLoader) v0.5.3.

## Známá omezení

- S `Mode=off` a zároveň `AirDash=0` se některá místa nepodařilo projít, viz
  [docs/LEVELS.md](docs/LEVELS.md).
- Speciální levely a jízdu v důlním vozíku mod nemění.
- Overlay ve fullscreenu, Super Sonic a souboje s bossy nejsou vyzkoušené.
- `Sonic_xp.exe` je vyzkoušený jen po titulní obrazovku.

## Sestavení

Je potřeba Visual Studio s nástroji C++ pro x86. Spusť `build.cmd`, výsledek bude v `build\`.

## Dokumentace

- [docs/RESEARCH.md](docs/RESEARCH.md): adresy, hodnoty a jistota
- [docs/LEVELS.md](docs/LEVELS.md): průchodnost levelů
- [docs/TESTING.md](docs/TESTING.md): co se ověřilo a co ne

Repo neobsahuje žádné soubory hry. Mod vznikl s pomocí AI.
