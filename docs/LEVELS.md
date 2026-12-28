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

