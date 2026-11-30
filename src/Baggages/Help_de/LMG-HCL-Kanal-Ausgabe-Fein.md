### Helligkeit in 0,01-%-Schritten senden

Sendet die Soll-Helligkeit zusätzlich mit höherer Auflösung über das KO `Status-Soll-Helligkeit (0,01 %)` (`DPT 8.010`, 2 Byte, 0,00 … 100,00 %).

Sinnvoll für Leuchten, die sehr weit herunterdimmen können, z. B. über ein DALI-Gateway. Das bisherige KO (`DPT 5.001`, 1 Byte) kann Helligkeiten nur in Schritten von rund 0,39 % ausgeben.

- Verfügbar, wenn der Datentyp der Status-Ausgabe das 1-Byte-Helligkeits-KO enthält.
- Das bisherige KO wird weiterhin gesendet. Ein Wert größer 0 wird dort mindestens als 1/255 (ca. 0,39 %) ausgegeben, damit eine eingeschaltete Leuchte nie als „aus“ erscheint.
- Ist die Option aktiv, sendet der Kanal schon bei Änderungen ab 0,01 %. Dadurch können etwas mehr Telegramme entstehen.
