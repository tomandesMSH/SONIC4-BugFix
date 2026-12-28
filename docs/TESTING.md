# Testy

Všechno proběhlo 28. 12. 2026 na kopii hry v okně 1280x720.

## Ověřeno ve hře

| Test | Mod vypnutý | Mod zapnutý |
|---|---|---|
| Rychlost 5 ve skoku, puštěný směr | 0 asi za 0,2 s | beze ztráty |
| Rychlost 5 na zemi, puštěný směr | 0 asi za 0,35 s | po 0,56 s ještě 3,4 |
| Dráha po puštění ve vzduchu | 22 px | 250 px |
| Kutálení ze svahu ve Splash Hill 1 | 2,7 na 3,7 | 3,0 na 8,9 a průjezd smyčkou |
| Pád z kutálení | běžný pád | zůstane v kouli |

- Homing: normální letí 15 px za snímek, slabý 9, vypnutý cíl nikdy nezaměří.
- Řetěz pěti nepřátel ve Splash Hill 3 projde s modem stejně jako bez něj.
- F9 načte config a každý přepínač se projeví samostatně. F8 přepíná overlay.
- `Enabled=0` vrátí původní zpomalování na zemi i ve vzduchu.
- Neznámé exe: mod nic nezapíše a důvod uvede v logu.
- Soužití s AliceModLoaderem ze Sonic4_ModLoader v0.5.3.

## Neověřeno

- **Fullscreen:** na testovacím počítači zůstal bílý i bez modu, takže se overlay nedal posoudit.
- `Sonic_xp.exe` v levelu, jen start a titulní obrazovka.
- Super Sonic, bossové a dohrání celých levelů.
