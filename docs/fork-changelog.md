# Fork-Changelog – Piko 35040 (dl7mo)

Versionsschema: `<upstream-Basis>+dl7mo.<Zähler>`. Der Zähler läuft über alle Fork-Änderungen fort, die Basis wechselt nur, wenn ein neuer `upstream/main`-Stand eingespielt wird. Die Upstream-Historie bleibt unverändert in [CHANGELOG.md](../CHANGELOG.md).

Die Versionszeichenfolge ist rein dokumentarisch: Sie passt nicht in `char versionString[6]`. Web und Lua zeigen deshalb weiter die Upstream-Basis (aktuell `0.17`). Der CRSF-„Parameter Version Number“ kommt projektlokal aus `firmware/ESP32_Sound_Mini_S3/fork_version.h` (`APP_PARAM_VERSION = 200 + FORK_SEQ`) und wird bei jeder Änderung sowie bei jedem Upstream-Merge erhöht.

## v0.17+dl7mo.23 (2026-12-04, Prüfstand)

- **Prüfstand folgt wieder der echten Web-UI:** `pruefstand/build.py` las bisher nur den ersten `R"HTML(...)"`-Block von `RCSOUND_HTML`. Seit der Auslagerung des Reed-/IR-Tabs nach `reed_web.h` fehlten dadurch der komplette Tab und `/reed_ui.js` in der simulierten Seite. Die Parserlogik liegt jetzt in der projektlokalen Datei `fork_page.py`; `build.py` bindet sie nur noch ein und setzt angrenzende C-Strings und HTML-Makros (`page.macros`, aktuell `REED_TAB_HTML`) je Board-Variante zusammen. `/reed_ui.js` wird als Inline-Script eingebettet. `pruefstand.html` wurde neu erzeugt.
- **Simulation kennt Reed/IR:** Die projektlokale Datei `mock_sound_fork.js` liefert die neuen JSON-Felder und Routen (`/api/reed/test`, `/api/ir/learn`, `/api/ir/clear`, `/api/ir/status`, `/api/led-order`, `/reed_ui.js`) und bildet den Lernablauf ohne echte Fernbedienung nach. `mock_sound.js` bleibt upstream-nah und hat nur wenige Haken; eingebunden wird die Erweiterung über das bestehende `mock_uses`. Damit läuft `python3 pruefstand/build.py --check` wieder fehlerfrei (vorher 44 Fehler).
- Reine Werkzeug-/Simulationsänderung, keine Firmware-Logik angefasst; `src/RC_Common/` bleibt upstream-identisch. Host- und RC_Common-Tests, Manifest-Prüfung sowie Builds für `s3` (98,3 % Flash) und `c3` (99,8 % Flash) sind grün. CRSF-Cache-Token jetzt 223. **Kein Hardware-Test nötig.**

## v0.17+dl7mo.22 (2026-12-03, Upstream-Merge)

- **Upstream `v0.17` eingespielt:** WAV-Prüfung beim Hochladen (im Browser und am Modul über `wav_check.h`), Löschschutz für belegte Sound-Dateien, Upload-Log „Fertig“ nur bei Erfolg sowie ein README-Foto vom Funk-Testaufbau. Der Merge lief konfliktfrei; die projektlokalen Reed-/IR-Erweiterungen in `WebServerManager.cpp` und der `.ino` blieben erhalten. `src/RC_Common/` bleibt upstream-identisch bei **1.5.2**, Manifest grün.
- **C3-Flash wieder unter 100 %:** Mit den Fork-Erweiterungen überschritt `v0.17` das 1,25-MB-App-Segment des C3 (100,3 %). Da IR auf dem C3 ohnehin ein Stub ohne Hardware ist, entfallen dort jetzt auch die IR-Teile der Reed-&-IR-Webseite (IR-Pin-Karte, „Letzter IR-Befehl“, IR-Spalte und IR-JS). Die neuen JS-Bausteine `reedIrHeader()`, `reedIrCell()`, `reedIrPollStart()` und `reedIrSaveParams()` kapseln das in `reed_web.*`; auf dem S3 bleibt die Oberfläche unverändert.
- Host-Tests (14), RC_Common-Tests (55), Manifest-Prüfung sowie Builds für `s3` (98,3 % Flash) und `c3` (99,8 % Flash) sind grün. CRSF-Cache-Token jetzt 222. **Noch nicht auf Hardware getestet.**

## v0.16+dl7mo.21 (2026-12-01, Upstream-Merge)

- **Upstream `v0.16` eingespielt:** Lua-Ordner „Sound-Zuordnung“ (Dateiliste mit festen Positionen, gewählte Datei bleibt sichtbar), Web-Flasher/CI-Anpassungen und Prüfstand. Der Merge lief konfliktfrei; in der `.ino` kamen nur die Upstream-Änderungen hinzu, die projektlokalen IR-/Reed-Änderungen aus `dl7mo.20` blieben unverändert.
- `src/RC_Common/` bleibt upstream-identisch bei **1.5.2**, Manifest grün. Builds für `s3` (97,6 % Flash) und `c3` (99,6 % Flash) sind grün. CRSF-Cache-Token jetzt 221. **Noch nicht auf Hardware getestet.**

## v0.15+dl7mo.20 (2026-12-01)

- **IR-Empfänger-Pin konfigurierbar, neue Port-Rolle „IR“:** IR ist jetzt eine Projektrolle wie Reed (`APP_UROLE_IR` = 101, UI-Index 6, NVS `approleb`/`approlec`/`parole`; RC_Common sieht `UROLE_OFF`). Die Rolle gibt auf Port A/B/C die beiden RX/TX-Pins für die IR-Auswahl frei; zusätzlich sind die fest freien S3-Pins **IO9–IO13** wählbar. „Aus“ gibt bewusst keine Pins frei, „Reed“ und UART-Rollen ebenso wenig. Der konkrete Pin wird im Web-Tab „Reed & IR“ (Karte „IR-Empfänger“) gewählt, im NVS-Key `irpin` gespeichert und über `pin_options`/`pin_labels` in `/api/config` an die UI geliefert.
- **Sofortiger Wechsel nur ohne Kollision:** Ein neuer Pin wirkt sofort, wenn er auch mit den seit dem Start laufenden Port-Rollen frei ist; sonst erst nach dem Neustart (Hinweis im Tab, `pin` vs. `pin_active`). `irPinBootValidate()` prüft den gespeicherten Pin nach `loadConfig()` gegen die geladenen Rollen und fällt bei Bedarf auf IO11 zurück (`markDirty`). Die IR-Pin-Logik liegt komplett in den neuen Dateien `ir_pins.*`/`ir_monitor.*`/`ir_control.*`; `src/RC_Common/` bleibt unverändert.
- **Port A:** Rolle „IR“ zusätzlich zu Aus/CRSF/Reed. IO43 (TX) gibt beim Start das ROM-Bootlog aus, IO44 ist elektrisch die bessere Wahl. Auf dem C3 bleibt IR ein Stub: keine Rolle, keine Pin-Karte, kein zusätzlicher Flash.
- CRSF-Cache-Token jetzt 220. Host-Tests (14), RC_Common-Tests (55), Manifest-Prüfung sowie Builds für `s3` (97,6 % Flash) und `c3` (99,6 % Flash) sind grün. **Noch nicht auf Hardware getestet.**

## v0.15+dl7mo.19 (2026-11-28)

- **Gaswert-Reset beim Ausschalten:** Wird der Motorsound ausgeschaltet, verwirft `motorSpeedUpdate()` den gemerkten virtuellen Gaswert. Der nächste Start beginnt damit wieder bei `Drehzahl min` (z. B. 100 %) und rampt von 0 dorthin, statt den zuletzt gefahrenen Wert (z. B. 150 %) wieder aufzunehmen. Die Logik steckt in der host-testbaren Hilfsfunktion `motorSpeedResetOnStop()`; die `.ino` bleibt unverändert, `src/RC_Common/` ebenfalls.
- CRSF-Cache-Token jetzt 219. Host-Tests (10), RC_Common-Tests (55), Manifest-Prüfung sowie Builds für `s3` (97,2 % Flash) und `c3` (99,3 % Flash) sind grün. **Noch nicht auf Hardware getestet.**

## v0.15+dl7mo.18 (2026-11-28)

- **Rampenrichtung host-seitig abgesichert:** Die einzige Rampe aus `dl7mo.17` steckt jetzt in der Arduino-freien Hilfsfunktion `motorSpeedRampStep()` (`motor_speed_control.h`). Der neue Host-Test prüft explizit, dass „+“ den Wert erhöht, „−“ ihn verringert, die Rampe nicht überschwingt und nie negativ wird. Damit ist die beobachtete Invertierung direkt testbar; der bisherige Code-Pfad bleibt unverändert.
- CRSF-Cache-Token jetzt 218. Host-Tests (9), RC_Common-Tests (55), Manifest-Prüfung sowie Builds für `s3` (97,2 % Flash) und `c3` (99,3 % Flash) sind grün. **Noch nicht auf Hardware getestet.**

## v0.15+dl7mo.17 (2026-11-28)

- **Kein Überlauf, aber eine Logikkorrektur:** Nach Prüfung aller Zwischenwerte ist nirgends ein Integer-Überlauf im Speed-Pfad. Die beobachteten „Minus wird schneller / Plus wird langsamer“ kamen von der zusätzlichen 0→1-Hüllkurve aus `dl7mo.16`: Sie lief unabhängig von den Tasten weiter, während der Gas-Sollwert gleichzeitig geändert wurde. Jetzt gibt es **nur noch eine Speed-Rampe** (`actualSpeed` in `motor_speed_control.cpp`), die direkt auf das Ziel aus Gaswert und `Drehzahl min/max` zuläuft – beim Start von 0, beim Stopp nach 0. Ein Minus-Druck setzt ein `speedCap` auf den aktuell erreichten Wert, ein Plus-Druck hebt es auf; damit kann kein Befehl mehr in die falsche Richtung wirken.
- Der Aufruf in der `.ino` bleibt eine Zeile; kein neuer NVS-Key, keine UI-Änderung, `src/RC_Common/` unverändert. Der Gas-Ramppenwert aus dem Sketch wird nicht mehr gebraucht.
- CRSF-Cache-Token jetzt 217. Host-Tests (8), RC_Common-Tests (55), Manifest-Prüfung sowie Builds für `s3` (97,2 % Flash) und `c3` (99,3 % Flash) sind grün. **Noch nicht auf Hardware getestet.**

## v0.15+dl7mo.16 (2026-11-28)

- **Start-/Stopp-Rampe bis 0:** In der Fahrt bleibt die bekannte Abbildung Gas 0 % → `Drehzahl min`, Gas 100 % → `Drehzahl max` (z. B. 100 % → 200 %). Beim Einsetzen der `loop.wav` setzt eine Hüllkurve bei 0 an und läuft mit der eingestellten „Motor Rampe“ auf 1; beim Stopp läuft sie wieder auf 0, bevor die loop angehalten wird. Damit gibt es keinen Sprung auf `Drehzahl min` beim Start bzw. ein abruptes Ende beim Stopp.
- Dafür ersetzt eine einzige projektlokale Aufrufstelle in der `.ino` die bisherige Mapping-Zeile; die Logik samt host-testbarer `motorSpeedPlaybackBase()` liegt in `motor_speed_control.*`. Kein neuer NVS-Key, keine Web-UI-Änderung, `src/RC_Common/` unverändert.
- CRSF-Cache-Token jetzt 216. Host-Tests (9), RC_Common-Tests (55), Manifest-Prüfung sowie Builds für `s3` (97,2 % Flash) und `c3` (99,3 % Flash) sind grün. **Noch nicht auf Hardware getestet.**

## v0.15+dl7mo.15 (2026-11-27)

- **Fix für „Minus beschleunigt“:** Wenn der virtuelle Gaswert schnell auf 100 % hochgezählt wurde, lief die Rampe noch hinterher. Ein Minus-Schritt setzte den Sollwert z. B. nur von 100 auf 80 %, was über dem bereits erreichten Ramppenwert lag – die Rampe beschleunigte also weiter. `motorSpeedStepDown()` begrenzt den neuen Sollwert jetzt auf den bereits erreichten Wert (`last_throttle` aus dem Sketch, dort keine Änderung). Neue host-testbare Hilfsfunktion `motorSpeedDownClamp()`.
- CRSF-Cache-Token jetzt 215. Host-Tests (8), RC_Common-Tests (55), Manifest-Prüfung sowie Builds für `s3` (97,2 % Flash) und `c3` (99,3 % Flash) sind grün. **Noch nicht auf Hardware getestet.**

## v0.15+dl7mo.14 (2026-11-27)

- **Letzter IR-Befehl im Web-Tab:** Die Reed-&-IR-Seite zeigt in einer neuen Karte Protokoll, Adresse, Command, die zugeordnete Aktion (oder „ohne Zuordnung“) und das Alter des letzten empfangenen NEC/NEC2-Frames. Der Frame wird zentral in `ir_control.cpp` beim Empfang notiert – auch ohne Zuordnung und während des Lernmodus. `GET /api/ir/status` liefert dazu die Felder `last_protocol/_address/_command/_action/_age_ms`; der Tab pollt nur, solange er sichtbar ist (1 s). Alles flüchtig, kein NVS-Key, keine Änderung an `WebServerManager.cpp` oder `src/RC_Common/`.
- CRSF-Cache-Token jetzt 214. Host-Tests (7), RC_Common-Tests (55), Manifest-Prüfung sowie Builds für `s3` (97,2 % Flash) und `c3` (99,3 % Flash) sind grün. **Noch nicht auf Hardware getestet.**

## v0.15+dl7mo.13 (2026-11-27)

- **Motorsound-Drehzahl per IR/Reed:** Zwei neue Aktionen `Drehzahl +` und `Drehzahl -` (IDs 7/8, alte IDs 0..6 unverändert) erhöhen/verringern einen virtuellen Gaswert von 0–100 %. Er greift nur bei eingeschaltetem Motor und ohne konfigurierten CRSF-Speed-Kanal, läuft durch die bestehende Gasrampe und die Skalierung „Drehzahl min/max“ und ist flüchtig (nach Neustart wieder 0 %). Im Reed-Betrieb (Port A ohne CRSF) lässt sich der Motorsound damit per Fernbedienung oder Reed-Kontakt stufenweise verändern.
- Die Schrittweite ist im Web-Tab **„Reed & IR“** einstellbar (5–50 % in 5-%-Schritten, Default 20 %). Neue projektlokale Dateien `motor_speed_control.{h,cpp}` mit host-testbaren Hilfsfunktionen, neuer NVS-Key `vspstp`, JSON-Felder `reed.speed_step/_min/_max` und POST-Feld `reed_speed_step`. In `config.cpp` und `WebServerManager.cpp` kam keine neue Zeile hinzu; in der `.ino` nur ein Include und eine `else if`-Zeile in `Config()`.
- **IR-Speicher bewusst ohne Migrationspfad:** Gelernte IR-Codes bleiben unter dem vorhandenen NVS-Key `ircode`, der Blob enthält jetzt 9 statt 7 Einträge. Ein alter 7-Eintrags-Blob wird beim Laden verworfen; die Codes werden dann neu gelernt. Der nie veröffentlichte Zwischenstand `dl7mo.12` mit `ircode2` und Dual-Write wurde vor dem Commit wieder entfernt – daher der Zählersprung. Alle anderen Bestandsformate (Aktions-IDs 0..6, JSON-Defaults, `src/RC_Common/`) bleiben unverändert.
- CRSF-Cache-Token jetzt 213. Host-Tests (7), RC_Common-Tests (55), Manifest-Prüfung sowie Builds für `s3` (97,1 % Flash) und `c3` (99,2 % Flash) sind grün. **Noch nicht auf Hardware getestet.**

## v0.15+dl7mo.11 (2026-11-27)

- **IR-Steuerung statt nur Serial-Monitor:** Der IR-Empfänger liegt jetzt an **IO11** (S3, `ir_monitor.h`), Arduino-IRremote 5.0.0 bleibt nur bei `env:s3`. NEC und NEC2 werden auf gelernte Aktionen geprüft; Repeat-Frames werden ignoriert. Andere Protokolle erscheinen weiterhin im Serial-Monitor.
- Neue projektlokale Dateien `ir_code.{h,cpp}` (protokollunabhängige Code-Darstellung, host-testbar), `ir_control.{h,cpp}` (NVS-Key `ircode`, Lernmodus mit 10 s Timeout, Zuordnung `Code → Aktion`) und die zugehörigen REST-Routen in `reed_web.cpp`: `POST /api/ir/learn`, `POST /api/ir/clear`, `GET /api/ir/status`.
- **Web-Tab „Reed & IR“ ist jetzt aktionszentriert:** Eine Zeile pro Aktion mit Radio-Buttons für die Reed-Pins (intern weiterhin `Pin → Aktion` in `reedact`) und dem gelernten IR-Code. „IR lernen“ startet den Lernmodus, die UI pollt den Status und zeigt den Code hex an. Bei Kollision gewinnt die neue Zuordnung; die alte wird gelöscht. Die gewählten Reed-Pins werden weiterhin über `/api/config` gespeichert.
- **Additiv/rückwärtskompatibel:** `/api/config` liefert ein neues Feld `"ir"` mit `available`, `timeout_ms` und `codes`; der POST importiert `ir_<n>_protocol/_address/_command`. Alte Backups ohne IR-Feld bleiben gültig, `src/RC_Common/` bleibt unverändert. In `config.cpp` und `WebServerManager.cpp` nur je zwei dünne Aufrufstellen, in der `.ino` nur ein Kommentar (IO12 → IO11).
- Die geplante Modellbahn-Konfiguration (Port A = Aus, Port B/C = Reed, Aktionen per Reed oder IR) wird damit unterstützt; Port A bleibt ohne CRSF und ohne Funk.
- Der Tab heißt jetzt **„Reed & IR“** (vorher „Reed“); die interne Tab-ID `reed` bleibt unverändert, damit bestehende Links und JS-Aufrufe weiter funktionieren. Das Verdrahtungsdiagramm [`verdrahtung_mit_piko35040.drawio`](hardware-bilder/verdrahtung_mit_piko35040.drawio) und das zugehörige PNG zeigen jetzt den IR-Empfänger (TSOP31238) an IO11.
- CRSF-Cache-Token jetzt 211. Host-Tests (5), RC_Common-Tests (55), Manifest-Prüfung sowie Builds für `s3` (96,9 % Flash) und `c3` (99,0 %) sind grün. **Auf Hardware getestet (ESP32-S3-Zero, 27.11.2026):** Port A ohne CRSF, Reed auf Port B/C, IR-Lernen an IO11 und die aktionszentrierte Web-UI funktionieren. Die C3-Variante bleibt weiterhin nicht auf Hardware getestet.

## v0.15+dl7mo.10 (2026-11-24)

- Neuer projektlokaler IR-Serial-Monitor `ir_monitor.{h,cpp}`: Arduino-IRremote 5.0.0 dekodiert am **ESP32-S3 an IO12** (IR-Empfänger OUT → IO12, VCC → 3V3, GND → GND). Jeder empfangene Frame erscheint im Serial-Monitor (115200 Baud) als `IR: Protocol=… Address=… Command=… Raw-Data=…`. Unbekannte Protokolle werden zusätzlich als Roh-Timings ausgegeben, damit sich der Sender trotzdem identifizieren lässt. Kein Eingriff in Sound-/Reed-Logik, keine neuen NVS-/JSON-Felder, `src/RC_Common/` unverändert.
- Der Pin steht bewusst im lokalen Modul statt in der upstream-identischen `pins.h`. In der `.ino` nur zwei dünne Aufrufstellen; `lib_deps` nur bei `env:s3` (C3: IO12 nicht am Header, Flash knapp, daher Stub). CRSF-Cache-Token jetzt 210.
- Host-Tests (3), RC_Common-Tests (55), Manifest-Prüfung sowie Builds für `s3` (96,3 % Flash) und `c3` (98,4 %) sind grün. **Noch nicht auf Hardware getestet.**

## v0.15+dl7mo.9 (2026-11-23)

- Upstream-Merge auf `v0.15` eingespielt (Funk/ESP-NOW v0.14, Prüfstand, Browser-Sound-Aufbereitung, v0.15-Mischer-Reparatur). `RC_Common` ist damit upstream-identisch bei **1.5.2** (neu: `funk_link.{h,cpp}`, CRSF-Router-Port D); das Manifest ist grün.
- Textliche Konflikte in `ESP32_Sound_Mini_S3.ino`, `WebServerManager.cpp`, `XT_I2S_Audio.cpp` und `config.h` aufgelöst. Alle projektlokalen Reed-/Queue-/Bridge-Dateien blieben unverändert; in Upstream-Dateien nur die nötigen Aufrufstellen ergänzt.
- **Reed bleibt rein lokal:** `FunkMode_boot` wird bei Port A = Reed/Aus auf 0 gesetzt, `funk.loop()` läuft nur bei aktivem Funk, die 16 CRSF-Kanäle kommen weiter aus `crsf_bridge.cpp`. Web-Tab „Reed“ und neues Funk-Tab koexistieren (`TABS` enthält beide). Die Status-LED berücksichtigt `funk.conflict()`/`funk.dupAddr()` nur bei aktiver CRSF.
- Im Mischer ist upstreams Begrenzer mit 16-Bit-Maske statt `ApplyCompressor()` übernommen; die beiden lokalen Lautstärke-Korrekturen (kein `Volume = 100` beim Laden, kein `SetVolume()` in `NextSample()`) bleiben erhalten.
- **Achtung Hardware:** Port A liegt beim S3 jetzt auf RX/TX = IO44/43 (`Serial0`), Port C auf IO5/6 (`Serial2`). Die Reed-Pins folgen den `pins.h`-Makros; vorhandene Verdrahtung muss umgesteckt werden. Web-Anzeige und Doku zeigen jetzt IO44/43.
- CRSF-Cache-Token jetzt 209. Host-Tests (3), RC_Common-Tests (55), `sha256sum -c` sowie Builds für `s3` und `c3` sind grün. Beim C3 ist der Flash mit 98,4 % allerdings sehr knapp.
- **Noch nicht auf Hardware getestet.**

## v0.13+dl7mo.8 (2026-11-18)

- Die sofortige Lautstärke-Übertragung der Web-Regler (`m-vol`, `s-vol`) steckte als Fork-Diff mitten in `WebServerManager.cpp`: zwei `onchange`-Attribute, `liveVol()` und ein geändertes `testSound()`. Sie liegt jetzt als `appLiveVol()` plus zwei `change`-Listener im projektlokalen `/reed_ui.js` (`reed_web.cpp`). Das Backend `/api/sound` mit `{id,vol}` bleibt unverändert; das Verhalten ist gleich.
- `WebServerManager.cpp` ist an diesen drei Stellen wieder upstream-identisch. Kein neues API, keine neue Route, kein Eingriff in `src/RC_Common/`; CRSF-Cache-Token jetzt 208.
- **Auf Hardware getestet (ESP32-S3-Zero, 18.11.2026):** Die sofortige Lautstärkeübertragung der Regler und der Testbutton funktionieren wie vor dem Umbau. Die C3-Variante bleibt weiterhin nicht auf Hardware getestet.

## v0.13+dl7mo.7 (2026-11-18)

- Web-Tab „Reed“ zeigt bei jeder Pin-Zeile jetzt auch die zugehörige GPIO-Nummer, z. B. `RX (IO5)` / `TX (IO6)` (S3 Port A). Die Nummern kommen aus der vorhandenen Pin-Tabelle in `reed_trigger.cpp` (`pins.h`) und werden additiv als `pins:{rx,tx}` je Port in `/api/config` geliefert; bestehende Export-/Backup-Formate bleiben unverändert.
- Keine Upstream-Datei berührt; CRSF-Cache-Token jetzt 207.
- **Auf Hardware getestet (ESP32-S3-Zero, 18.11.2026):** Die GPIO-Anzeige im Reed-Tab stimmt. Die C3-Variante bleibt weiterhin ungetestet.

## v0.13+dl7mo.6 (2026-11-18)

- LED im Reed-Betrieb dunkel, solange die Flamme aus ist: `status_led_arbiter.cpp` prueft die Boot-Snapshot-Rollen und unterdrueckt die RC-Statusanzeige, wenn eine Portrolle `APP_UROLE_REED` ist. Damit gibt es kein „kein Signal“-Blinken (und kein blaues WLAN-Muster) mehr im Reed-Modus. `flameSet(false)` schreibt weiterhin sofort schwarz; die Flamme hat unveraendert Vorrang. Keine Upstream-Datei berührt; CRSF-Cache-Token jetzt 206.
- **Noch nicht auf Hardware getestet.**

## v0.13+dl7mo.5 (2026-11-18)

- Die Einstellung „LED Farbfolge“ war bisher nur im CRSF-Lua-Menü erreichbar – im Reed-Betrieb gibt es kein Lua-Menü. Neue Card „LED-Farbfolge (Status & Flamme)“ im Web-Tab „Reed“ (`reed_web.h`) mit Auswahl `RGB (S3-Zero)` / `GRB (Standard)`.
- Dafür projektlokale REST-Endpunkte `GET/POST /api/led-order` in `reed_web.cpp`; Schreiben setzt `config.LedRgb` und `markDirty()`. `updateLed()` und – bei aktiver Flamme – `flameUpdate()` übernehmen die Reihenfolge im nächsten Loop (kein Neustart nötig). Keine Upstream-Datei berührt; CRSF-Cache-Token jetzt 205.
- **Noch nicht auf Hardware getestet.**

## v0.13+dl7mo.4 (2026-11-18)

- Diagnose zur grünen Flamme: Der Grünanteil im Code war nicht die Ursache. Bei vertauschter WS2812-Farbfolge landet der rote Kanal im Grün der LED – weniger Grün im Code lässt die Flamme daher noch grüner erscheinen. Der ursprüngliche Mix (25 % Grün = warmes Orange) ist wiederhergestellt.
- Abhilfe ist die Lua-Einstellung „LED Farbfolge“ (`RGB (S3-Zero)` / `GRB`): Sie muss zur tatsächlich verbauten LED passen. Auch das bläuliche Blinken bei ausgeschalteter Flamme erklärt sich damit (vorgesehen ist violett bei WLAN, bzw. rot ohne Signal). Keine Upstream-Datei berührt; CRSF-Cache-Token jetzt 204.
- **Noch nicht auf Hardware getestet.**

## v0.13+dl7mo.3 (2026-11-18)

- Leere Sound-Plätze (`(leer)` oder fehlende Datei) lassen `I2SAudio.Play()` trotzdem `Playing = true` setzen; `NextSample()` bleibt stumm und räumt das Flag nie auf. Bei einem leeren **Start**-Platz blieb die Motor-State-Machine dadurch dauerhaft in `STARTING` – `loop.wav` startete nie. Bei leeren Sound-1–4-Plätzen blieben `Sound_play[]` und `testSoundActive[]` hängen.
- Neues projektlokales Modul `sound_playback.*` mit `soundPlaybackSanitize()`: Erkennt `Playing && !FileOK`, ruft `I2SAudio.Stop()` und entfernt damit auch den stummen Playlist-Eintrag. Aufruf in `motor_control.cpp` **vor** dem `crsfActive`-Return (wirkt also auch im Reed-Betrieb) und in `sound_trigger.cpp` für die One-Shots.
- Keine Upstream-Datei berührt: `.ino`, `XT_I2S_Audio.cpp`, `WebServerManager.cpp`, `config.cpp` und `src/RC_Common/` bleiben unverändert. CRSF-Cache-Token jetzt 203.
- Host-Tests (projektlokal und RC_Common), Manifest-Prüfung und Builds für S3/C3 grün. **Noch nicht auf Hardware getestet.**

## v0.13+dl7mo.2 (2026-11-18, bisher v0.15)

- Basis: upstream v0.13, `src/RC_Common/` wieder upstream-identisch (1.4.0). Die früheren Eingriffe (Rolle 5, Manifest, Version, Tests, README) sind daraus entfernt.
- Reed ist jetzt eine **projektlokale Rolle** `APP_UROLE_REED` = 100 (`reed_roles.h`). NVS-Migration: gespeicherte Werte 5 aus dl7mo.1 werden beim Laden auf 100 umgerechnet. Port B/C liegen in eigenen App-Schlüsseln (`approleb`/`approlec`); RC_Common sieht für Reed weiterhin `UROLE_OFF`.
- Lua/Web zeigen Reed als letzten Dropdown-Eintrag (Index 5 ↔ Wert 100), inklusive Ausblendung der Baudrate. Das Mapping steckt in `app_roles_bridge.*`; `buildLuaMenu()` ist wieder upstream-identisch.
- Die verbleibende Reed-Sonderlogik (CRSF-Ping, Timeout, Kommando-Queue, Motor, Sound-Trigger, LED-Arbitration) liegt in eigenen Dateien; die `.ino` enthält nur noch dünne Aufrufe.
- **CRSF entkoppelt:** `uint16_t Version` im Sketch ist wieder upstream-identisch (13). Der Cache-Token für Konfiguratoren steht jetzt in `fork_version.h` (aktuell 202). Damit berührt kein Versions-Update mehr eine Upstream-Datei.
- Reed-Tests in projektlokale Host-Tests ausgelagert (`firmware/ESP32_Sound_Mini_S3/tests/`). RC_Common-Hosttests, Manifest-Prüfung und Builds für S3/C3 grün. **Noch nicht auf Hardware getestet.**

## v0.13+dl7mo.1 (bisher v0.14, damals RC_Common 1.5.0)

- Reed-Trigger ist jetzt eine Port-Rolle statt einer Compile-Option: Port A (Default CRSF) ist um Aus/Reed erweiterbar, Port B/C zusätzlich um Reed. Alle Pins eines Reed-Ports laufen als Eingänge mit Pull-up, ohne UART; die Baudrate wird dafür ausgeblendet.
- Neuer Web-Tab „Reed“: je Reed-Port und Pin (RX/TX) Aktion wählen (Keine, Sound 1–4, Motor Ein/Aus, Flamme Ein/Aus) und per Testbutton auslösen. Entprellzeit 5–500 ms (Default 50 ms), gespeichert in NVS und im Konfigurations-Export/-Backup.
- Reed-Impulse und Web-Testbuttons legen ihre Aktion in eine gemeinsame 16-Eintrags-Kommando-Queue; Ausführung in `loop()` über einen zentralen Executor. Motor-Toggle und Flammen-LED nutzen dieselben Funktionen wie die übrige Steuerung; die Flamme überlagert die Status-LED, solange sie an ist.
- Rollenwechsel wirken wie bisher erst nach Neustart (Boot-Snapshot), Aktionen und Entprellzeit sofort. Das Lua-Menü zeigt die neue Rolle und blendet die Baudrate bei Reed aus; die Pin-Aktionen bleiben Web-only.
- Backup-/Export-Import: neue Felder additiv, alte Sicherungen bekommen Defaults. RC_Common-Hosttests und Builds für S3/C3 grün. **Noch nicht auf Hardware getestet.**
- Hinweis: Diese Version hatte RC_Common noch verändert (Rolle 5). In dl7mo.2 wurde das zugunsten der lokalen Rolle 100 zurückgenommen.
