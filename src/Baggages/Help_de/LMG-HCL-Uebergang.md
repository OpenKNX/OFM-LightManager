### Übergang zwischen Stützpunkten

Legt fest, wie Farbtemperatur und Helligkeit zwischen zwei Stützpunkten verlaufen. Die Werte an den Stützpunkten selbst bleiben gleich.

- **Linear** (Standard) – Farbtemperatur und Helligkeit ändern sich pro Minute immer um denselben Betrag in K bzw. %. Das Auge nimmt diesen Verlauf ungleichmäßig wahr: Änderungen bei warmem oder schwachem Licht fallen stärker auf.
- **An die Wahrnehmung angepasst** – Der Verlauf wirkt gleichmäßiger. Bei warmem und schwachem Licht sind die Schritte kleiner, bei kaltem und hellem Licht größer. Die Helligkeit folgt dabei der logarithmischen Kennlinie, die auch DALI verwendet.

Werte in der Mitte zwischen zwei Stützpunkten:

| Übergang | Linear | An die Wahrnehmung angepasst |
|---|---|---|
| 2000 K → 6500 K | 4250 K | ca. 3060 K |
| 1 % → 100 % | 50,5 % | 10 % |

Hinweise:

- Liegt einer der beiden Stützpunkte unter 0,1 % Helligkeit (auch bei 0 %), verläuft die Helligkeit zwischen ihnen linear.
- Slew-Rate, externe Quellen und adaptive Helligkeit wirken unverändert auf den berechneten Wert.
