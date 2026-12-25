<div align="center">

# Faster Startup

**GTA VI startet mit VODKA dreimal so schnell: von „Spielen“ bis zum Losspielen in rund 13 statt 40 Sekunden.**<br>
Ein kleiner Mod, der alles weglässt, was zwischen dir und dem Spiel steht und niemand braucht.

<img src="docs/comparison.webp" width="860" alt="Derselbe Start zweimal nebeneinander: ohne den Mod spielst du nach 38,3 Sekunden, mit Faster Startup nach 12,5">

<sub>In doppelter Geschwindigkeit, die Uhren zählen echte Sekunden. Schärfer: <a href="docs/comparison.mp4">dasselbe Video als MP4</a></sub>

[English](README.md)

</div>

## Was er macht

- **Bestätigt die Kontoauswahl von selbst**, samt der Wartezeit davor.
- **Lässt den Rundflug weg**, bevor du dich bewegen darfst. Das Ladebild blendet direkt zu deiner Figur über.
- **Lässt zwei Pausen weg**, je zwei Sekunden hinter dem Ladebild.
- **Liest Dinge einmal statt immer wieder**: die Shader-Datei des Spiels (105.000 Häppchen), NVIDIAs Profilsammlung (21-mal), VODKAs 10.000 Shader-Dateien (zweimal).
- **Verhindert „Laden fehlgeschlagen“** nach langem Warten auf der Kontoauswahl und einen seltenen Absturz kurz nach „Spielen“.

Missionen, Zwischensequenzen, die Geschichte, deine Spielstände und das Wiederbeleben bleiben unberührt. Keine Datei des Spiels wird verändert.

## Installieren

1. **Spiel schließen.**
2. **[Neueste Version herunterladen](https://github.com/Zlizz3R/faster-startup/releases/latest)** (`Faster-Startup-1.0.0.zip`) und entpacken.
3. **VODKA-Ordner öffnen.** <kbd>Win</kbd>+<kbd>R</kbd> drücken, `%LOCALAPPDATA%\VODKA` eintippen, Enter. Es ist der Ordner, in dem `vodka.exe` liegt.
4. **Die beiden Ordner `plugins` und `mods`** aus dem Download dort hineinkopieren. Windows legt die Dateien zu denen, die schon da sind.
5. **Spiel wie immer starten.** Fertig, einzustellen gibt es nichts.

Du brauchst **GTA VI 1.0.2.1**, **VODKA** (getestet mit 0.9.1) und **VISE 0.9.0**. Bei jeder anderen Spielversion schaltet sich der Hauptteil ab.

**Läuft er?** Die Kontoauswahl huscht ohne Klick vorbei. In `VODKA\vise.log` stehen Zeilen, die mit `[faster-startup]` beginnen.

**Entfernen:** `plugins\faster-startup.asi`, `plugins\faster-startup.ini` und `mods\faster-startup-early.dll` löschen.

## Gemessen

Gleicher PC (Ryzen 9 9950X3D, RTX 5090), gleicher Spielstand, gleiche Mods. Die Uhr läuft ab „Spielen“, bis du dich bewegen kannst. Ohne den Mod wurde die Kontoauswahl nach einer halben Sekunde weggeklickt.

| du kannst spielen nach | ohne | mit Faster Startup | |
|---|---|---|---|
| 5120×1440, rund 20 Mods (3 und 5 Starts) | 42,0 s | **13,5 s** | 68 % weniger |
| Fenster mit 1920×1080, das Video oben | 38,3 s | **12,5 s** | 67 % weniger |

Deine Zahlen hängen von Prozessor, Festplatte und deinen anderen Mods ab.

## Einstellungen

Du musst nichts ändern. Jeder Teil hat einen Schalter in `plugins\faster-startup.ini` (1 = an, 0 = aus), zum Beispiel `skip_camera_flight=0`, wenn du den Rundflug magst.

## Wenn etwas nicht stimmt

- **Es wird nichts schneller:** In `VODKA\vise.log` nach `[faster-startup]` suchen. Steht dort nichts, liegen die Dateien im falschen Ordner oder VISE fehlt. Nach einem Update des Spiels wartet der Mod auf eine neue Version.
- **„Laden fehlgeschlagen“ beim ersten Start nach einem Treiber- oder VODKA-Update:** VODKA baut dann alle Shader neu, fast eine Minute lang, und so lange wartet das Spiel nicht. Ohne den Mod ist es genauso, und deinem Spielstand fehlt nichts: *Spiel laden* wählen. Ab dem nächsten Start geht es wieder schnell.
- **„Controllerverbindung getrennt“ beim Laden:** eine beliebige Taste berühren. Der Mod drückt dafür F24, eine Taste, die keine Tastatur hat. Benutzt eines deiner Programme F24, stelle `send_f24=0` ein.
- **Speicher:** In den ersten Sekunden braucht der Mod rund 390 MB mehr und gibt sie etwa 20 Sekunden nach dem Laden wieder her.
- **Etwas anderes:** [Meldung schreiben](https://github.com/Zlizz3R/faster-startup/issues) und `VODKA\vise.log` anhängen (darin kann dein Windows-Benutzername stehen).

Lizenz: [PolyForm Noncommercial 1.0.0](LICENSE). Kein Produkt von Rockstar Games, VODKA, VISE oder NVIDIA.
