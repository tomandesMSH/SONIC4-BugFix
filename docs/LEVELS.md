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

