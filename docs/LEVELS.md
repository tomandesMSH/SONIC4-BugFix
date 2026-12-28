# Průchodnost levelů

## Závěr

- **S air dashem (`AirDash=1`) se nenašlo místo, které by bez homingu nešlo projít.**
- **S `Mode=off` a zároveň `AirDash=0` se nepodařilo projít tři místa**, viz tabulka.
  Dvě z nich jsou nad propastí bez dna.
- S novou fyzikou a normálním homingem robot prošel všechny mezery, kde se tato kombinace
  zkoušela. Přímé srovnání s původní fyzikou proběhlo v závěru Splash Hill 3, výsledek byl stejný.

Levely nikdo nedohrál od začátku do konce. Místa se vybrala z dat levelů a ta podezřelá
se zkoušela robotem ve hře.

## Postup

1. `tools/levels.py` přečetl všech 17 map a vypsal nepřátele, kteří visí nad hlubokým
   propadem. Vyšlo 61 skupin.
2. Podle mapy se vyřadila místa s pevným dnem nebo jinou cestou.
3. Na zbylá místa se Sonic přenesl ve hře a robot je zkoušel s homingem i bez něj.
   Před každým pokusem se level načetl znovu, aby nepřátelé nechyběli.

## Vyzkoušeno ve hře

| Level | Místo (x) | Bez homingu, s air dashem | Bez homingu i air dashe | Slabý homing |
|---|---|---|---|---|
| Splash Hill 3 | 2578 až 3000 | prošlo | **neprošlo** | nezkoušeno |
| Splash Hill 3 | 14800 až 15000 | pád na spodní cestu | pád na spodní cestu | nezkoušeno |
| Splash Hill 3 | 15772 až 16320, bez dna | prošlo, 1 ze 6 časování | **neprošlo** | prošlo |
| Casino Street 2 | 5450 až 5700 | prošlo | neprošlo, dole je spodní cesta | prošlo |
| Casino Street 2 | 9990 až 10560 | prošlo | neprošlo, dole je spodní cesta | prošlo |
| Casino Street 2 | 13570 až 13700 | nezkoušeno | prošlo | nezkoušeno |
| Mad Gear 1 | 20001 až 20416, bez dna | dosáhlo na sloup a pokračovalo | nezkoušeno | prošlo na druhý pokus |
| Mad Gear 1 | 20448 až 20790, bez dna | prošlo, 1 ze 17 pokusů s dashem | **neprošlo** | neprošlo, viz níže |
| Mad Gear 2 | 17400 až 17680 | nebylo potřeba | prošlo za cenu zásahu | nezkoušeno |

### Nejtěžší místa

**Mad Gear 1, druhá parní tryska (x 20448).** U hrany střechy stojí nepřítel, který Sonica
srazí do propasti. Air dash je potřeba stisknout až pozdě v pádu, při rychlosti zhruba
5 px za snímek. Se slabým homingem robot neprošel, protože dashoval příliš brzy. Pozdní dash
funguje stejně ve všech režimech, takže by měl pomoct i tam, ale vyzkoušené to není.

**Splash Hill 3, závěr (x 15772).** Řada nepřátel leží přesně na dráze letu z pružiny.
Bez homingu je potřeba dashovat ještě při stoupání.

## Jen podle dat

- **Splash Hill 1 a 2, Casino Street 1 a 3, Lost Labyrinth 1 až 3:** pod podezřelými místy
  je dno, plošina, lano nebo pružina. Ve hře se nezkoušely.
- **Zbylá místa ve Splash Hill 3, Casino Street 2, Mad Gear 1 a 2:** podle mapy mají dno,
  lano, pružinu, trysku nebo plošinu. Ve hře se nezkoušela.
- **Mad Gear 3, všichni bossové a E.G.G. Station:** žádná skupina nepřátel nad propastí.
  Souboje s bossy bez homingu se nezkoušely.
- **Speciální levely a důlní vozík:** mod jejich fyziku nemění.
