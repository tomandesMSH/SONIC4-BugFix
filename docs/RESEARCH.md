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

