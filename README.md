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

