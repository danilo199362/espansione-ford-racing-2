# Ford Racing 2 - Expansion v3.1.98

[Download v3.1.98](https://github.com/danilo199362/espansione-ford-racing-2/releases/tag/v3.1.98) · [Release notes](RELEASE_NOTES.md) · [Source code](Sorgenti) · [Guida italiana](LEGGIMI.txt) · [English guide](INSTALL_EN.txt) · [License](LICENSE.txt)

[Public Patch 26.02](https://github.com/danilo199362/mod-ford-racing-2/releases/tag/v26.02) → [Expansion 3.1.98](https://github.com/danilo199362/espansione-ford-racing-2/releases/tag/v3.1.98) → [Ford Challenge 0.8.40](https://github.com/danilo199362/ford-challenge-ford-racing-2/releases/tag/v0.8.40)

Close Ford Racing 2 (PC 2004). Install the patch first, then run the expansion installer in the same folder. Keep `FR2-Backup-Expansion`. For a new installation or when prompted, select your local Ford Racing 3 folder containing `fr3.exe`. Update every LAN computer.

## Novità

In Sorpasso il limite del traffico passa dal 92% all’80% della velocità di riferimento. In Drift sui 12 tracciati fuoristrada, in entrambi i sensi, a Difficile e Super difficile hai 2:30 e un obiettivo di 9.900 punti. In multiplayer il tempo vale per ogni giro. La telemetria facoltativa registra anche la velocità dei bot.

A gioco chiuso installa i pacchetti nella stessa cartella di Ford Racing 2 PC 2004. La patch pubblica funziona anche da sola. Per Ford Challenge installa prima la patch e l’espansione. Se richiesto, indica la cartella di Ford Racing 3 che contiene `fr3.exe`.

## Build

Run `.\Compila.ps1 -Verifica` in PowerShell with Python 3.12 x64. The build compares its output with `Riferimento.sha256`.

## Changes since 3.1.95

- In **Overtake**, traffic now targets 80% of your reference speed, down from 92%. The minimum cap remains 18 km/h. The change applies to Ford Collection and Ford Challenge.
- In **Drift**, all 12 off-road tracks in both directions give you 2:30 and a 9,900-point target on Hard and Super Hard. Easy keeps its target. Medium uses an intermediate target. Both give you at least 2:30.
- In solo Drift, reach the target and cross the finish line before time expires. Scores above 9,900 still count. In split screen and LAN, the timer resets each lap. A late lap scores zero and the race continues.
- Optional local telemetry records player and AI speed, acceleration, position, difficulty and power in Standard Race, Duel, Drafting, Elimination and Relay. With `Telemetry=1` under `[Expansion]` in `Expansion.ini`, F9 marks an instant in the CSV under `FR2Mod/Telemetry`. Updating preserves your setting.

## Drift sui percorsi fuoristrada

Sui 12 percorsi fuoristrada, in entrambi i sensi, a Difficile e Super
difficile hai 2 minuti e 30 secondi. A Facile e Medio hai almeno 2:30.
Se il vecchio limite era più lungo, lo conservi a questi due livelli.
In singolo il tempo vale per tutta la gara. Raggiungi l'obiettivo e
taglia il traguardo prima dello scadere. Puoi superare i 9.900 punti
e registrare il punteggio completo.

Facile conserva i punti richiesti per la pista. Medio è a metà strada
fra Facile e 9.900, arrotondato al centinaio più vicino. Difficile e
Super difficile richiedono 9.900 punti. Per FC69 con la Escort RS2000
su White Sands inverso servono 5.000, 7.500, 9.900 e 9.900 punti.

In LAN e a schermo condiviso il tempo vale per ciascun giro. Se scade
perdi solo i punti del giro. Vince chi ottiene il totale più alto.
Aggiorna tutti i PC della partita LAN. Per la carriera installa prima
questa espansione, poi Ford Challenge 0.8.40. Asfalto e ovali invariati.

## Telemetria delle gare

Duello, Gara standard, Inseguimento, Eliminazione e Staffetta registrano
i dati del giocatore e degli avversari in FR2Mod\Telemetry quando
Telemetry=1 nella sezione [Expansion] di Expansion.ini. Il valore attuale
viene conservato durante l'aggiornamento. I dati restano sul PC.

Durante il sorpasso puoi premere F9 per segnare il momento nel CSV.
La registrazione è automatica anche senza F9. I campioni includono
velocità in km/h, accelerazione, posizione, modello, difficoltà e
moltiplicatore di potenza. In Duello viene indicato anche il rivale
attivo. I campi aggiunti sono descritti in Sorgenti\README.txt.

Le regole di gara e le prestazioni dei veicoli rimangono invariate.

## Sorpasso

La velocità del traffico è limitata all'80% della velocità di riferimento
del giocatore. Nella 3.1.95 il limite era del 92%. Per esempio, a 150 km/h
costanti il limite scende da 138 a 120 km/h. La regola vale anche per le
auto reinserite dopo il sorpasso e per tutte le difficoltà.

Restano invariati il limite minimo di 18 km/h, la frenata graduale, la
distanza tra le auto, il tempo disponibile, gli obiettivi e i punteggi.
La modifica si applica sia in Collezione Ford sia in Ford Challenge.

## Lingue dei testi in gioco

Il gioco usa la lingua già selezionata in Ford Racing 2. Sono disponibili
inglese (britannico e americano), tedesco, francese, italiano, spagnolo,
portoghese, ceco, polacco e russo. Le due varianti inglesi condividono
i testi aggiunti. I nomi propri dei modelli e dei circuiti importati restano
quelli del catalogo. Non cambiano voci, regole di gara e salvataggi.

Per il supporto completo installa, a gioco chiuso, la patch 26.02 della tua
edizione e l'espansione 3.1.98. Se usi Ford Challenge aggiorna poi alla
0.8.40. La patch base funziona anche da sola. Per ceco, polacco e russo
servono i file originali del gioco in LANGUAGE e la coppia fontdata e
fontbase in FONTS con estensione cz, po o ru. Se manca un file di questi
tre pacchetti viene usato l'inglese. Nessuna modifica al registro.

Aderenza della Focus Air Force Reserve e della GT70 Concept

La 3.1.94 ripristina il rapporto tra aderenza posteriore e anteriore
del Ford Racing 3 originale sulla scala di Ford Racing 2.
Su asfalto il valore posteriore passa da 37,50 a 42,12 per la GT70
e da 32 a 36,39 per la Focus. Fuori strada la Focus passa da 30 a
33,5 al posteriore, come all'anteriore. Sterzo, sospensioni, motori,
rapporti e pneumatici anteriori rimangono invariati.
La modifica si applica ai due modelli anche fuori da Ford Challenge.

Chiudi il gioco, apri Installa-FR2-Espansione-DLL-3.1.98.exe e scegli
la cartella con fr2.exe. Dalla 3.1.95 puoi aggiornare direttamente.
Conserva FR2-Backup-Expansion. Ford Challenge 0.8.40 può restare
installata. Per giocare in LAN aggiorna l'espansione su tutti i PC.
Per verificare le gomme esegui Verifica-aderenza-3194.py con Python
3.12 indicando la cartella di Ford Racing 2 come argomento.

Contagiri delle storiche nella 3.1.93

Sulla Model T Sedan del 1923 e sulla Model A Roadster del 1931 sono
sparite le ombre delle vecchie cifre tra le tacche del contagiri.
Il quadrante resta da 5.000 giri. La zona rossa comincia a 4.000.
Lancetta, motori e rapporti del cambio restano invariati.

Record di Turbo e Staffetta nella 3.1.92

Dopo la gara in singolo premi Invio e conferma le iniziali se richiesto.
In Ford Challenge e Collezione Ford vedrai i cinque giri più veloci
per modalità, pista, verso e classe del veicolo. I tempi di Turbo
e Staffetta restano separati da quelli di Sfida a tempo.

La 3.1.98 conserva i tempi già salvati e protegge le iniziali della
classe successiva durante la scrittura. Se il vecchio gioco non aveva
registrato un tempo, occorre ripetere la gara per inserirlo.

Sorpasso e Drift continuano a classificare i punti. Se hai già Ford
Challenge 0.8.25, basta aggiornare l’espansione.

Tempo Drift nella 3.1.91

Hai il 20% di tempo in più rispetto alla 3.1.90 a ogni difficoltà.
In Collezione Ford e Ford Challenge il limite vale per tutta la prova.
In LAN e a schermo suddiviso hai il 20% in più per ogni giro.
In LAN installa la 3.1.98 su tutti i PC.

A parità di auto e difficoltà, le piste più lunghe danno più tempo.
Con la Falcon XR8 del 2003 a Difficile hai 48,05 secondi sull’Ovale 1
di Ford Racing 3, 120,49 a Lost Village e 150,06 a Bay Bridge.
A Lost Village il limite precedente era di 100,41 secondi. Devi ancora
fare 22.700 punti e tagliare il traguardo entro il tempo disponibile.
Obiettivi, moltiplicatori e record salvati restano invariati.

Record di Ford Challenge in Drift e Sorpasso nella 3.1.90

Dopo una sfida in singolo premi Invio per vedere pilota, veicolo e punti.
Ford Challenge e Collezione Ford condividono i cinque migliori risultati
per profilo, modalità, circuito e verso. Se il punteggio entra nei primi
cinque, la riga appare in giallo e il gioco annuncia il nuovo record
quando le voci sono attive. Il ritiro lascia invariati i punteggi.

La carriera non assegna emblemi o coppe della Collezione. Il tempo sul
giro resta separato. Per registrare un risultato che mancava prima
della 3.1.90 occorre ripetere la gara.

Se hai la 3.1.91 e Ford Challenge 0.8.25, aggiorna solo l’espansione.

Falcon XR8 e tempo Drift nella 3.1.89

Sulla Falcon XR8 del 2003 è stata rimossa la fiammata della GT90 usata
come base per la conversione. La correzione vale per entrambi i livelli
di dettaglio interessati e si applica anche aggiornando dalla 3.1.88.

La 3.1.89 aveva aumentato del 10% i limiti della 3.1.88.

Record in singolo per Drift e Sorpasso

Dopo la gara in Collezione Ford, premi Invio per aprire RECORD DELLA PISTA.
Come in Inseguimento, accanto alla posizione trovi PILOTA, VEICOLO e PUNTI.
Il giallo evidenzia il risultato appena entrato tra i primi cinque.
Una riga libera mostra F.R, VUOTO e 0. Un vecchio risultato senza il nome
dell'auto mantiene il punteggio e mostra tre trattini al posto del veicolo.

I record sono separati per modalità, profilo, circuito e verso. Conta il totale
della prova, anche a tempo scaduto. Ritirandoti puoi consultare i record
senza salvare i punti parziali. Premi di nuovo Invio per continuare.

Sorpasso usa gli stessi punti del risultato di gara, inclusi i bonus per i
sorpassi puliti. I tempi registrati fino alla 3.1.87 restano nei vecchi
archivi e non permettono di ricostruire i punti. I nuovi punteggi partono
dalla prima prova completata con la 3.1.88 o successiva.

Per trasferire i record del profilo N, conserva DriftN.dat, DriftCarsN.dat
e OvertakeN.dat nella cartella SAVEDATA\FR2Collection311 della tua copia.
I punteggi Drift precedenti restano validi.

Su una copia nuova installa prima la patch 25.97, poi l'espansione 3.1.98
e infine Ford Challenge 0.8.27 se vuoi la carriera aggiuntiva.

Drift multigiocatore

In LAN e a schermo suddiviso la schermata CLASSIFICA usa le due colonne
del riepilogo di Ford Racing 2. Mostra posizione, nome e punti di ogni
pilota. DNF indica un ritiro. Ogni giocatore deve completare tutti i giri
anche se supera il tempo limite di uno di essi.

Con la patch 25.97 già installata basta aggiornare l'espansione.
In LAN usa la 3.1.98 su tutti i PC. Il rilevamento confronta il moto
con l'orientamento della vettura. Una derapata inizia da 6,5 gradi
per almeno 0,10 secondi, a partire da circa 33 km/h e con almeno
1,4 m/s di velocità laterale. La soglia di mantenimento è 4,5 gradi.
Gli avvisi di derapata compaiono per un secondo al centro della
visuale del pilota. Ogni derapata vale gli stessi punti di prima.
Il tempo viene arrotondato al centesimo di secondo.
Il limite vale per tutta la prova in singolo e per ciascun giro in
LAN e a schermo suddiviso. Gli obiettivi di punti restano invariati.
In Collezione Ford, selezionando Drift trovi nome, descrizione e aiuto
della modalità. Vincendo sui 30 circuiti in entrambi i sensi ricevi
la coppa Drift con il messaggio originale di vincita del trofeo.
Con Telemetry=1, all'uscita dalla gara Expansion-score.txt registra
anche il riepilogo Drift locale per facilitare la verifica dei punti.

Correzione dell'avvio con Drift

Lo stato della gara e le posizioni del menu ora usano la memoria
riservata ai dati. Corretto il crash all'avvio della 3.1.6 e lo stesso
problema nella selezione LAN. Aggiorna entrambi i pacchetti prima di giocare.

Drift in LAN e a schermo suddiviso

A gioco chiuso installa prima la patch 26.02 della tua edizione e poi
l'espansione 3.1.98 nella stessa cartella. In LAN aggiorna tutti i PC.
L'host sceglie Drift dopo Staffetta, imposta giri e difficoltà. I bot
partecipano al punteggio. Il cronometro riparte a ogni giro. Se sfori,
perdi i punti del giro in corso e puoi proseguire. Vince chi totalizza
più punti. A parità prevale il tempo totale più basso, poi il numero
di giocatore più basso. I bot ancora in gara 30 secondi dopo l'ultimo
giocatore umano vengono classificati come ritirati.

In alto a sinistra trovi la posizione, con punti e moltiplicatore
subito sotto. In alto a destra trovi il giro, con il tempo residuo
subito sotto. Dopo l'ultimo giro compare FINISH e il computer prende
la guida della tua auto. Tempo e punteggio si fermano mentre gli altri
completano la gara.

Drift in Collezione Ford

Giocatore singolo > Collezione Ford > Drift, subito dopo Staffetta.
Scegli auto, pista, verso e difficoltà. Alla voce Giri compare un
trattino. Puoi fare quanti giri vuoi entro un unico limite di tempo.
Raggiungi il punteggio e taglia il traguardo prima dello zero per
vincere, anche al primo giro. Se mancano punti al passaggio, continua.
A tempo scaduto la prova termina con una sconfitta. I record esistenti
restano validi. Il timer in alto a destra continua tra i giri.
Il cronometro parte quando l'auto inizia a muoversi.

La derapata vale punti in base a velocità, angolo e durata. Entra in
curva sopra i 33 km/h e mantieni la sbandata. Il moltiplicatore sale
fino a x5. Raddrizzando l'auto hai 0,85 secondi per collegare le curve.
Un urto rilevato, un testacoda, un salto o la retromarcia interrompono
la serie. I punti già guadagnati restano validi.

Su 3,5 km gli obiettivi iniziali sono 6.000, 12.000, 18.000 e 24.000
punti da Facile a Super difficile. La lunghezza della pista modifica
gli obiettivi. Il tempo tiene conto anche della velocità dell'auto.
Questi valori sono da provare in pista.

Per ogni pilota i cinque punteggi migliori per circuito e verso sono
in SAVEDATA\FR2Collection311\Drift1.dat, Drift2.dat o Drift3.dat.
Vinci in entrambi i sensi per l'emblema. Ottieni tutti i 30 emblemi
per la coppa Drift. Il trofeo generale continua a richiedere le 11
coppe precedenti. Drift resta separato dalla carriera.
Con Ford Challenge 0.8.25, Drift si sblocca vincendo una prova Drift
nella carriera. La tabella dei punti è condivisa con la Collezione Ford.

Per aggiornare dalle versioni da 3.1.87 a 3.1.93 chiudi il gioco e seleziona la cartella
con fr2.exe nell'installer della 3.1.98. Conserva la cartella di backup.

Novità della 3.1.4

Per ogni coppa della Collezione Ford vinci su tutti i 30 circuiti
in entrambi i sensi. La regola vale per tutte le 11 modalità in singolo,
a qualsiasi difficoltà. Due vittorie nello stesso verso contano una volta.
L’emblema richiede entrambe le vittorie sulla stessa pista e nella stessa
modalità. Servono tutte le 11 coppe per il trofeo della Collezione.
Turbo, Sorpasso e Staffetta mostrano a fine gara la coppa appena vinta.

Le coppe già ottenute restano valide. Turbo, Sorpasso e Staffetta mantengono
le vittorie registrate per verso. Per le otto modalità originali il vecchio
salvataggio non distingue i versi. Per le coppe ancora da ottenere in queste
modalità occorre vincere in entrambi i sensi a partire dalla 3.1.4.

A gioco chiuso puoi aggiornare direttamente dalla 3.1.3 con l’installer.
Mantieni entrambi i moduli FR2Collection311.asi e FR2Directions314.asi.
La Ford Challenge 0.8.15 resta compatibile. Per trasferire i progressi
copia anche SAVEDATA\FR2Collection311, che contiene i file Pilot1.dat,
Pilot2.dat, Pilot3.dat e i nuovi Directions1.dat, Directions2.dat,
Directions3.dat in base ai piloti utilizzati. In Program Files la cartella
si trova nel VirtualStore personale di Windows.

Novità della 3.1.2

La riga sopra il distacco in Duello e Inseguimento segue il modello
dell'avversario attuale. Per la Air Force Reserve Ford Focus il nome
in questa riga è senza anno per rispettare il limite del gioco.
Sulle 24 auto importate la vista a distanza usa la carrozzeria convertita
anche quando il gioco non associa il modello a uno slot del pilota.
Restano invariati la soglia di scomparsa, la fisica e i salvataggi.

Novità della 3.1.1

In Collezione Ford, giocando da soli con veicoli diversi, i bot di
Eliminazione, Duello e Inseguimento possono usare anche le auto importate
della classe scelta. La presenza di un modello specifico dipende dal sorteggio.
I messaggi in gara identificano il modello effettivo anche con colori diversi.

Le vittorie in Turbo, Sorpasso e Staffetta sono distinte da Gara standard.
Vinci sullo stesso circuito in entrambi i sensi, a qualsiasi difficoltà,
per ottenere il suo emblema. Completa i 30 circuiti della modalità per
ottenere la coppa nella seconda pagina delle Coppe Collezione Ford.
La prima vittoria in un verso conta una sola volta. Le sconfitte non contano.

Senza Ford Challenge i nuovi progressi iniziano da zero, separati per pilota
in SAVEDATA\FR2Collection311. Le vecchie vittorie di Gara standard non
identificano la modalità o il verso. Con Ford Challenge 0.8.10 installata
rimangono attivi la sua pagina delle coppe e il suo salvataggio separato.
Non serve disinstallare Ford Challenge per aggiornare l'espansione.

L'installer aggiunge plugins\FR2Collection311.asi e genera le tre coppe
localmente. Conserva il modulo FR2X82.dll della 3.1 per la compatibilità
con l'installer della Ford Challenge. Per ricompilare servono anche i
Build Tools di Visual Studio con C++ per x86.


[English instructions](INSTALL_EN.txt) · [Guida italiana](LEGGIMI.txt) · [License](LICENSE.txt)

Per Ford Racing 2 PC 2004 serve la patch DLL 25.86, pubblica o privata,
oppure una versione successiva che dichiari la compatibilità.

In modalità Turbo ogni pilota ha una barra da 16 tacche per giro.
Ogni tacca vale 1,25 secondi, per un totale di 20 secondi. Tieni
premuto il tasto Turbo per usare la spinta. Quando lo rilasci, la spinta
si interrompe e conservi i secondi rimasti. Al giro successivo la barra
torna piena. Ogni pilota ha la propria riserva in singolo, LAN e schermo diviso.

La 3.0.8 usa la posizione dei mozzi animati e il profilo delle gomme
da ferme per allineare le 24 auto importate all'asfalto alla partenza.
Il riferimento è la griglia di Route 50. La correzione è solo visiva.
Fisica, sospensioni, aderenza e collisioni restano invariate.
In LAN usa la stessa versione su tutti i PC.

In Staffetta il fantasma raggiunge al massimo 120 km/h. Il cambio
automatico scatta dopo 30 secondi senza scia. In scia perfetta il
conto alla rovescia procede a velocità 10 volte maggiore e il cambio
richiede 3 secondi. Vale in singolo, schermo suddiviso e LAN.

La 3.0.5 controlla la distanza delle gomme dalla strada per ogni
auto importata. Regola solo la posizione del modello sullo schermo,
anche dopo i cambi in Staffetta. Fisica, collisioni, posizione in gara
e auto originali restano invariate.

La 3.0.3 corregge i replay in singolo di Staffetta, Turbo e Sorpasso.
Usa Vedi replay a fine gara, prima di iniziare la successiva. Le scelte
dei veicoli, i comandi aggiuntivi e le traiettorie restano in memoria
per la riproduzione. La funzione non invia dati in LAN.

La 3.0.4 mostra una fiammata in salita di marcia ad alti giri e fino
a tre al rilascio durante la decelerazione. In LAN il PC di chi guida
trasmette la fase della fiammata agli altri giocatori. Usa la 3.1.98
su tutti i PC. Il comportamento dei bot resta invariato. La 3.1.98
mostra la barra del Turbo in alto a sinistra anche nella visuale
interna, con la stessa indicazione della carica della visuale esterna.
La 3.1.98 mostra la freccia di Staffetta anche nella visuale interna. In LAN
l'host sceglie la classe Stock Car e ogni pilota può scegliere il colore.
La stessa classe resta valida per tutti i cambi, inclusi quelli dei bot.
Per le prove in LAN usa la stessa patch e la 3.1.98 su tutti i PC.

1. Chiudi il gioco. Se necessario aggiorna prima la patch della stessa edizione.
2. Avvia Installa-FR2-Espansione-DLL-3.1.98.exe e scegli la cartella con fr2.exe.
3. Dalle versioni 3.1.88–3.1.91 e 2.9.94–3.0.9 puoi lasciare vuota la casella di Ford Racing 3. Alla prima
   installazione o quando cambiano i dati, per esempio dalla 2.8.9, scegli
   anche la cartella locale di Ford Racing 3 con DATA e SND.
4. Premi "Install / Update". L'aggiornamento diretto conserva Expansion.ini,
   i salvataggi e i file originali in FR2-Backup-Expansion. Non disinstallare
   la versione precedente e conserva la cartella di backup.
5. In LAN usa la stessa versione di patch ed espansione su tutti i PC.

Se il backup è incompleto o i dati sono stati modificati, l'installer si
ferma prima di sostituirli. Conserva i file e controlla il messaggio.

## Novità della 2.9.94

La 2.9.94 migliora la guida del fantasma in Staffetta. Segue la linea
del circuito, adatta altezza e inclinazione al fondo e rallenta prima
delle curve. La freccia gialla ha tratti di spessore doppio.

Versione precedente 2.9.93

La 2.9.93 ripristina le fiamme dei due scarichi laterali della Mustang
GT-R Concept del 2004 guidata dal giocatore dopo il cambio in Staffetta.
Al rilascio sopra i 5.250 giri usa i quattro fotogrammi di ciascun lato.
Restano invariati motore, quadro strumenti e comportamento dei bot.

Versione precedente 2.9.92

La 2.9.92 assegna il quadro della F1 del 1948 alla Escort RS2000 del
1973 e alla RS200 del 1985. Il contagiri esterno arriva a 7.000 e
8.000 giri rispettivamente. Le tarature dei motori restano invariate.
In Staffetta il quadro completo passa da classico a moderno e viceversa
al cambio di vettura, in singolo e in LAN. Lo schermo suddiviso conserva
la sua visualizzazione compatta.

Versione precedente 2.9.91

La 2.9.91 corregge le fiamme al rilascio dopo il cambio in Staffetta
per il giocatore alla guida della GT90 Concept e della FR200.
Usa entrambi gli scarichi della GT90 e solo quello sinistro della FR200.
Restano invariati i bot, i quadri strumenti e i parametri del motore.

Versione precedente 2.9.9

La 2.9.9 corregge le fiamme al rilascio dopo il cambio in Staffetta
sulla Ford GT e sulla Focus Air Force Reserve guidate dal giocatore.
La GT usa entrambi gli scarichi, la Focus quello destro. Le visuali,
la fisica, gli avversari e le soglie del motore restano invariati.

Versione precedente 2.9.89

La 2.9.89 corregge le fiamme allo scarico della Indigo Concept guidata
dal giocatore dopo il cambio in Staffetta. L'animazione usa gli scarichi
della vettura in uso anche quando la Staffetta riutilizza una riserva.
Nessuna variazione alla fisica, alle visuali o alle altre vetture.

Versione precedente 2.9.88

La 2.9.88 corregge il cambio di visuale con Invio dopo il passaggio
alla Mustang GT 2005 in Staffetta. Il controllo usa anche la posizione
della telecamera e ignora lo specchietto. Sulle Ford GT, Indigo Concept,
GT90 Concept e FR200 guidate dal giocatore, il rilascio ad alti giri
avvia la sequenza di fiamme sugli scarichi del modello in uso.
Fisica, prestazioni, avversari e file dei veicoli restano invariati.

Versione precedente 2.9.87

La 2.9.87 sincronizza le fiamme di scarico con la vettura attiva dopo
ogni cambio in Staffetta, anche in LAN e a schermo suddiviso. Se manca
il segnale in multigiocatore, il gioco usa regime e acceleratore locali.
La Focus Air Force Reserve usa lo scarico posteriore e la Mustang GT-R quelli laterali.
Escort RS Cosworth, GT70 e Falcon XR8 perdono le fiamme fuori posto
ereditate dai modelli di base. Nessuna modifica alla fisica.

Versione precedente 2.9.86

La 2.9.86 raccorda il bordo in cemento di The Railroad vicino al muro
esterno, in entrambe le direzioni. Sui tracciati importati, in caso di
velocità o coordinate fuori scala, il gioco può riposizionare la vettura
sulla linea di gara all'ultima progressione valida. In LAN ogni PC gestisce
il proprio pilota e l'host gestisce anche i bot.

In Staffetta, dopo un cambio d'auto, se Invio non cambia la visuale
entro 150 ms, la DLL riprova sulla telecamera locale. Il recupero funziona
in singolo e in LAN. Lo schermo suddiviso mantiene i comandi nativi.

Versione precedente 2.9.85

La 2.9.85 aggiorna solo la Staffetta in singolo, schermo suddiviso e LAN.
Con veicoli uguali tutti ricevono lo stesso modello a ogni cambio.
Con veicoli diversi ogni pilota ha la propria rotazione. Il sorteggio
conta anche il modello iniziale e usa quelli ancora disponibili prima
di ricominciare. Nelle classi piccole evita, quando possibile, i tre
modelli più recenti. La gara verifica la riserva anche ai cambi pari.

I colori caricati per lo stesso modello vengono distribuiti tra i piloti.
Le auto monocolore restano tali. Ogni vernice aggiuntiva delle importate
occupa uno degli 11 spazi condivisi con i modelli. Una gara lunga può
quindi disporre di meno colori di quelli offerti dal garage.

Versione precedente 2.9.84

La 2.9.84 interviene solo sui quattro fari anteriori della Mustang GT-R
Concept 2004 importata. Il punto luce segue il centro del vetro a cupola
con 2 mm di margine. L'alone è più piccolo, soprattutto sotto il bordo
superiore. L'intensità di base continua a dipendere dal circuito.
Le altre auto, la Mustang GT 2005, le luci posteriori e la fisica sono invariate.

[Confronto GT-R](Fari-Mustang-GTR-2.9.84.csv) con la revisione Fari e FR100.
La simulazione misura lo scarto in pixel tra il punto luce e il vertice
della lente, su nove angoli da -60 a +60 gradi a 5, 10 e 20 m.
Il test aggiuntivo `Verifica-alone-2984.py` accetta il percorso di fr2.exe
originale del 2004 e usa Unicorn nell'ambiente di compilazione.
Controlla i calcoli dell'alone su cinque angolazioni per le due coppie di fari.

Revisione precedente 2.9.83, Fari e FR100

Questa revisione usa il quadro moderno per la FR100 Concept del 2003.
Il contagiri arriva a 8.000 giri con il rosso a 7.000. I valori del motore
e i rapporti rimangono invariati. Sono stati corretti i fari anteriori
delle 3 Fuoristrada e delle 7 Prestazioni importate. La GT70 usa i fari
sollevati anche di giorno. Il circuito regola ancora la luce dinamica.
Le Classic, le Storiche e le Moderne mantengono le correzioni precedenti.

Fari-FR100-2.9.83.csv confronta le posizioni dei punti luce rispetto al vetro
esterno del modello dettagliato aggiornato. Simulazione a 1920 x 1080,
a 5, 10 e 20 m, su nove angoli tra -60 e +60 gradi. Sulla Mustang GT-R
il punto luce superiore resta leggermente piu' avanzato per evitare che
la cornice nasconda il bagliore di lato. Il confronto misura le proiezioni
geometriche. Non misura la luminosita' in gara.

La 2.9.83 centra la luce sui vetri dei fari anteriori della Model A e
delle sette Classic importate. Usa il materiale acceso di Ford Racing 3
e rimuove le lenti sovrapposte in lontananza dove il modello già le include.
La pista controlla ancora l'intensità. Cerchi, luci posteriori e guida invariati.

La 2.9.82 usa geometria e texture dei cerchi di Ford Racing 3 su tutte
le 24 auto importate, comprese Model T e Model A. Mantiene il disegno
delle razze anche in movimento. Per Mondeo e Mustang 2005, alla distanza
massima usa le ultime ruote separate disponibili nel modello di FR3.
La fisica, la posizione dei mozzi, i fari e le auto originali restano invariati.

La 2.9.81 riporta le sorgenti luminose dei due fari anteriori della
Model A Roadster del 1931 alla posizione di Ford Racing 3, circa 6 cm
più avanti. Gli altri 23 modelli importati restano invariati.

La 2.9.8 allinea i punti luce anteriori alle lenti dei modelli importati.
Ogni vettura usa i propri fari anche nella griglia iniziale e dopo un
cambio in Staffetta. Il circuito continua a regolare l'intensità.
Restano invariati stop, retromarcia, cerchi e prestazioni.

La 2.9.7 recupera dai dati locali di Ford Racing 3 le parti fisse dei
fanali posteriori della Capri Mk III e della SVT Lightning Concept.
I cerchi delle auto importate mantengono lo stesso disegno e la stessa
finitura anche in velocità. La geometria dettagliata sostituisce la
variante sfocata. Restano invariati stop, retromarcia e fisica.

Staffetta dalla 2.9.6

In Staffetta la 2.9.6 sorteggia la sequenza per tutta la gara fino
a nove giri. Con Uguali tutti ricevono lo stesso modello a ogni cambio.
Con Diversi ogni pilota ha la sua sequenza e il gioco cerca di evitare
doppioni fra i piloti allo stesso giro. Ogni pilota esaurisce i modelli
della sequenza prima di ripeterli. Con due auto l'alternanza è inevitabile.
I modelli con una sola vernice partecipano anche con Uguali. Le vernici
disponibili vengono distribuite in ordine casuale. Il colore del fantasma
rimane sulla sua auto al cambio. In LAN usa la 3.1.98 su tutti i PC.

Versioni precedenti

Aggiornati solo gli stop e le luci di retromarcia delle auto importate.
I punti luce seguono le superfici dei fanali di FR3. Le 17 auto dotate
di luci di retromarcia mostrano luce bianca quando si inserisce la retro.
Gli stop rossi e le luci di retromarcia restano visibili anche di giorno.
Fari anteriori, fisica, colori e sequenza delle auto in Staffetta invariati.

Staffetta ora applica la vernice di ciascun pilota quando crea la
riserva e la mantiene dal fantasma all'auto guidata. Con Uguali tutti
ricevono lo stesso modello a ogni cambio. I colori disponibili vengono
distribuiti prima di ripetersi, anche nei giri successivi. La regola
vale in singolo, a schermo suddiviso e in LAN.

In Staffetta, a ogni cambio ciascun pilota riceve un colore casuale
per la propria riserva, sia con Uguali sia con Diversi. Il colore del
fantasma resta sulla vettura dopo il cambio. In tutte le modalità i bot
in griglia ricevono colori casuali e i giocatori conservano la scelta
iniziale. Le vernici possono ripetersi se i piloti superano i colori
disponibili. Sulle griglie miste più grandi il limite di caricamento
del gioco può ridurre le varianti disponibili per le auto importate.
I modelli con una sola vernice conservano quella. In LAN usa la 3.1.98
su tutti i computer per vedere gli stessi colori.

In Staffetta, scegli Uguali nelle opzioni di gara per avere lo stesso
modello per tutti a ciascun cambio. Al primo cambio la riserva è diversa
dall'auto di partenza se la classe lo permette. Al secondo arriva un
altro modello per tutti.
Ogni pilota insegue la propria auto fantasma e cambia quando la raggiunge
o quando scade il tempo. Piloti su giri diversi possono guidare modelli
diversi. Con Diversi rimane la selezione mista nella classe scelta.
In LAN vale l'impostazione confermata dall'host.

In Staffetta per giocatore singolo puoi scegliere da 1 a 7 avversari
e da 2 a 9 giri nelle opzioni di gara. Ogni pilota insegue la propria
auto di riserva all'inizio di ogni giro successivo al primo. Su 2 giri
c'è un cambio per pilota, su 9 giri ce ne sono 8. Le opzioni in LAN
e a schermo suddiviso restano invariate.

Rimangono le correzioni della 2.9.0 per il traguardo in Staffetta e per
i coni sui tre circuiti di Colonial Run e City Highway in entrambi i sensi.

## Novità della 2.8.9

Le 18 scie del Turbo sono lunghe il doppio e si muovono a velocità
doppia rispetto alla 2.8.8. Lo spessore resta invariato. Il centro
della strada rimane libero in singolo, in LAN e a schermo suddiviso.
La spinta, la durata del Turbo e la calibrazione delle auto restano
invariate. Usa la 3.1.98 su tutti i PC della partita LAN.

## Novità della 2.8.8

Per confrontare i due punti di Giappone C su due copie separate del gioco, esegui il controllo geometrico in sola lettura. Il test esamina i limiti delle chiome, la visibilità orizzontale e le due facce delle foglie. Il controllo visivo in gara resta necessario.

~~~powershell
python -B .\Verifica-alberi-288.py "D:\FR2-2.8.7" "D:\FR2-2.8.8"
~~~


[Confronto per modello e metodo di calcolo](Calibrazione-2.8.7.md)

Sui tratti asciutti di cinque circuiti stradali importati sparisce la
scia d'acqua artificiale in entrambi i sensi. I guadi restano bagnati.
Su Giappone C sono corretti i limiti di visibilità delle chiome in due
zone e le foglie sono visibili anche dal lato opposto. Nessuna nuova
texture. La calibrazione dei veicoli e l'aderenza restano invariate.
Usa la 3.1.98 su tutti i PC della partita LAN.

Dalla versione 2.8.7

Calibrazione individuale di 22 auto importate fra Classiche, Moderne,
Prestazioni e Fuoristrada. La 2.8.7 usa i dati di FR3 per distinguere i
modelli e i valori della rispettiva classe FR2 per limitarne le prestazioni.
Le auto originali, Model A e Model T conservano il comportamento precedente.

Dalla versione 2.8.6

Le 18 scie del Turbo hanno spessore doppio rispetto alla 2.8.5.
Durata, posizione, trasparenza e spinta rimangono invariate.
Su City Highway, in entrambi i sensi, i pali e le luci restano visibili
a distanza maggiore. Anche i due pali che ne erano privi hanno ora
un alone luminoso. Installa la stessa versione su tutti i PC in LAN.

Dalla versione 2.8.5

Colonial Run e Asuka Battle, tutti i tracciati nei due sensi.
La visibilità dello scenario ora tiene conto delle dimensioni degli oggetti.
Le file di alberi con origine distante sono associate a settori più vicini.
Il calcolo avviene sulla copia locale di ogni giocatore, anche in LAN.

Dalla versione 2.8.4

Le 18 scie del Turbo hanno spessore doppio. Posizioni e durata sono invariate.
Solo sui tracciati importati, FR2 usa per ogni ruota i valori originali
di attrito e resistenza di FR3. L'installer crea FR2Mod/Terrain284.dat
da DATA/ASCII/SURFACE.DAT, TRACKS.DAT e dai materiali locali del 3.
Non usa i profili Guida. Il motore fisico e gli pneumatici restano quelli
di FR2 con la taratura dell'espansione. In LAN aggiorna tutti i PC.

Dalla versione 2.8.3

Con il Turbo attivo, 18 scie si muovono verso i quattro bordi della
visuale. Il centro della strada resta libero. L'effetto si attenua
vicino agli strumenti e funziona separatamente per ogni giocatore
a schermo diviso. Spinta e durata restano invariate.

Dalla versione 2.8.2

A Logging Company, in entrambi i sensi, la simulazione genera il 40%
di fiocchi in più. Ogni fiocco è più grande del 12%. Anche in schermo
diviso la nevicata è più fitta. La velocità di caduta, la trasparenza
e l'aderenza restano invariate.

Dalla versione 2.8.1

Con il Turbo attivo le scie laterali passano da 4 a 12 per lato.
Le nuove scie partono in momenti diversi nella stessa fascia della visuale.
Spinta e durata del Turbo restano invariate. In schermo diviso ciascun
pilota vede le scie solo quando usa il proprio Turbo.

Dalla versione 2.8

Su Logging Company ora nevica in entrambi i sensi. La configurazione
originale di FR3 prevede la neve per ALASBF e ALASBR. La DLL ricrea la
nevicata con fiocchi che scendono anche da fermi e seguono la prospettiva
della visuale di ciascun pilota. La simulazione non modifica l'aderenza,
la fisica o il meteo degli altri percorsi.

Dalla versione 2.7

Su City Highway gli aloni dei 240 punti luce ora sono visibili anche
arrivando dal lato opposto. La modalità inversa può usare lo stesso
scenario del percorso normale. La 2.7 aggiunge solo le facce posteriori
degli aloni in entrambi gli scenari, mantenendo le facce anteriori, i
colori e le posizioni della 2.6.3.

Dalla versione 2.6.3

Su City Highway le 240 luci in ciascun senso di marcia usano lo
stesso gruppo di visibilità dei pali. Questo evita il controllo aggiuntivo
che poteva nascondere le luci di un intero settore. La distanza massima
resta di 495 metri. Nessuna modifica alle texture o alle prestazioni delle auto.

Dalla versione 2.6.2

Nella visuale con lo specchietto la Convertible del 1946, la Ranchero GT
del 1972 e la Fairlane GT del 1966 usano il tachimetro tondo di FR2 con
la marcia a destra. Il fondo scala di 280 km/h o 160 mph copre la velocità
teorica calcolata in ultima marcia al limitatore, circa 245,5 km/h senza
Turbo. Il contagiri esterno e le prestazioni restano quelli della 2.6.1.

Sulle 24 auto importate la zona rossa comincia al limite del motore
e il quadrante prosegue per altri 1.000 giri. Le Classiche importate
usano il centro azzurro della lancetta. I quadranti da 5.000 giri per
Model T e Model A vengono generati dai file locali di FR2. Sono rimasti
invariati gli strumenti delle auto originali, le cambiate e la fisica.

Sulla RS200 del 1985 (Fuoristrada) la 2.4 rimuove il secondo pilota e
il volante della Ford EX rimasti nel modello da vicino e a media distanza.
Restano il pilota della RS200 e il casco adattato. Le altre auto e
i parametri di guida della 2.3 rimangono invariati.

La 2.3 modifica solo lo sterzo delle 24 vetture importate. Il ritorno al
centro segue la categoria FR2. Lo sterzo entra più gradualmente su 23
auto. La F1 del 1948 conserva la velocità di sterzata già più bassa.
L'angolo massimo si riduce progressivamente in velocità in base al passo.
Motori, rapporti, gomme, freni e sospensioni restano quelli della 2.2.


## Funzioni già disponibili nella 2.2

In Staffetta scegli i giri nelle opzioni di gara. In LAN decide l'host. In singolo il minimo è di due giri.

Le 24 auto importate usano il gruppo sospensioni della 2.1.1 per correggere i rimbalzi in griglia. Restano le carreggiate, la distribuzione delle masse della 2.1.3. La prova in pista della Capri su FLORA resta da confermare.

La Capri Mk I RS2600 conserva i rapporti e la curva di coppia. A pieno
acceleratore il cambio automatico ora consente la scalata quando il regime
previsto nella marcia inferiore scende sotto 4250 giri/min. Rimangono
500 giri/min di margine rispetto al passaggio alla marcia superiore.

In Staffetta, in singolo, a schermo diviso e in LAN, le riserve vengono
sorteggiate nella classe scelta. Con Diversi si usano modelli distinti
quando possibile. Ogni pilota evita di ripetere la sua auto iniziale se
ci sono almeno tre modelli. Con due modelli si alternano le due auto.
Il limite di 11 modelli complessivi, incluse le auto iniziali, mantiene
il carico entro il massimo precedente. Usa la 3.1.98 su tutti i PC in LAN.

Come la 2.1.2, questa versione usa la distribuzione dei pesi, la frenata e le curve di tenuta laterale di FR3 per le 24 auto importate. Conserva motori, rapporti, masse totali, resistenza aerodinamica e trazione longitudinale della 2.1.1. La ripartizione dei carichi e le sospensioni possono comunque influenzare la partenza e l’uscita dalle curve.

## Verifica della neve

La compilazione include testSnow28.c per entrambe le direzioni, auto
ferma e in movimento, visuale singola e schermo suddiviso. Per controllare
anche il caricamento e la selezione del circuito con il file originale
del 2004, esegui il test in sola lettura con Unicorn e Keystone.

~~~powershell
python -B .\Sorgenti\verify83.py "D:\Ford Racing 2\fr2.exe"
~~~

Per la verifica visiva prova Logging Company all'avvio e lungo il primo
rettilineo, poi ripeti in senso inverso. Passa a Oil Refinery e controlla
che la nevicata scompaia.

## Verifica dei contagiri

[Tabella per modello](Contagiri-2.6.2.csv). La Capri Mk I e la Convertible del
1946 hanno un limite di 5.000 giri e una scala da 6.000 come in FR3.

~~~powershell
python -B .\Verifica-contagiri.py "D:\FR2-2.6.1" "D:\FR2-2.8.6" "D:\FR3"
~~~

## Verifica di City Highway

Il controllo confronta due installazioni, verifica le facce anteriori e posteriori, le distanze e le posizioni
delle luci e controlla che gli altri percorsi e le vetture siano invariati.

~~~powershell
python -B .\Verifica-City.py "D:\FR2-2.6.3" "D:\FR2-2.8.6"
~~~

## Verifica della RS200

Per confrontare i modelli installati puoi eseguire il controllo seguente.

```powershell
python -B .\Verifica-RS200.py "D:\FR2-2.3" "D:\FR2-2.4"
```

## Verifica dello sterzo

Con due copie separate del gioco puoi confrontare le curve della 2.2 e della 3.1.93. Il controllo legge i file installati senza avviare il gioco. Verifica gli angoli, la risposta ai comandi e il ritorno al centro. Confronta anche i file della fisica e dei motori.

```powershell
python -B .\Verifica-sterzo.py "D:\FR2-2.2" "D:\FR2-2.8.6"
```

## Verifica dell'assetto

[Rapporto 2.1.2 per le 24 auto](Verifica-2.1.2.csv). Il confronto copre i 118 rapporti di marcia, i parametri del motore, la massa complessiva e le tabelle degli pneumatici. Per ripetere i controlli con due installazioni della stessa edizione, esegui da questa cartella con Python 3.12

```powershell
python -B .\Verifica-assetto.py "D:\FR2-2.1.1" "D:\FR2-2.8.6" "D:\FR3"
```

La velocità a pari giri e la forza motrice per chilo sono confronti teorici. Il controllo non misura i tempi di accelerazione su pista.

## Verifica delle dimensioni

[Misure per le 24 auto](Misure-2.1.1.csv) confronta la 2.1, FR3 e la 2.1.1. Passo, carreggiate e dimensioni delle carrozzerie nella 3.1.98 sono quelli della 2.1.1. Le misure in metri sono ricavate dalla carrozzeria al dettaglio massimo, inclusi i gruppi ottici spenti. Passo e carreggiate sono misurati tra i centri dei mozzi. L’altezza indica l’ingombro verticale della scocca, esclusa la distanza da terra. Sono misure dei modelli di gioco.

## Ricompilare e confrontare

Usa Windows x64, PowerShell 5.1 o successivo, .NET Framework 4.8 e Python 3.12 x64 con il launcher `py`. Estrai la cartella completa, apri PowerShell al suo interno ed esegui

```powershell
.\Compila.ps1 -Verifica
```

Al primo avvio lo script crea un ambiente Python in `%LOCALAPPDATA%\FR2-Build\DLL251-Python312`. Usa pip per installare le versioni elencate in `Sorgenti/requirements.txt`, incluso Zig. Occorre accesso a Internet per scaricare le dipendenze. Con un ambiente Python già preparato puoi saltare pip e lavorare offline

```powershell
.\Compila.ps1 -Python "C:\Percorso\python.exe" -Verifica
```

La procedura compila in una cartella temporanea usando `Sorgenti` e `Prepara-manuale.py`, esegue i test e confronta tutti i risultati con [Riferimento.sha256](Riferimento.sha256). Solo dopo la verifica scrive gli eseguibili e la cartella DLL in `dist`. I file già distribuiti restano intatti. Una verifica fallita può lasciare visibili i risultati di un'esecuzione precedente. Per provare modifiche locali usa `.\Compila.ps1 -Sviluppo`, che scrive in `dist-dev` e segnala le differenze.

Per confrontare gli installer anche manualmente

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath '.\Installa-FR2-Espansione-DLL-3.1.98.exe', '.\dist\Installa-FR2-Espansione-DLL-3.1.98.exe'
```

SHA-256 dell'installer di riferimento

```text
306c882b2cecfbe2babe20ec992f86cccf7fdaa0dede78c66ba93b94330869cf
```

## Riproducibilità

Ambiente di riferimento con Python 3.12.8 x64, Zig 0.17.1 e csc.exe 14.8.10001.0 di .NET Framework. Versioni diverse possono dare impronte diverse. Mantieni `.gitattributes` nel repository per conservare i byte originali anche nei file di testo.

Il compilatore genera ogni volta una data e un identificativo del modulo. Lo script release_meta.py azzera la data e calcola l'identificativo dai contenuti appena compilati. Le date dei file compressi sono fisse. La verifica confronta l'intero risultato con le impronte di questa revisione.

## Sorgenti e dati di partenza

- `Sorgenti/Package.cs` e gli altri file C# generano il convertitore e l'installer. `events.c` e le intestazioni contengono la logica dell'espansione.
- `Sorgenti/Patch251` contiene una copia dei soli sorgenti e dati di base necessari alla compilazione e ai test. L'installer non distribuisce i plugin della patch.
- LocalAssets.cs verifica gli input e i risultati delle 790 trasformazioni mediante le impronte di manifest.txt. Generazione contiene le regole per i modelli, gli effetti e i percorsi. I file sono prodotti in una cartella temporanea dai dati locali di FR2 e FR3. Alla fine vengono applicate le correzioni della 3.1.98. Conserva FR2-Backup-Expansion per la disinstallazione.
- L'installer include un interprete Python temporaneo per eseguire le regole senza installare Python sul PC. archive.py estrae i componenti necessari dalla [distribuzione ufficiale CPython 3.12.8 x64](https://www.python.org/ftp/python/3.12.8/python-3.12.8-embed-amd64.zip) verificata tramite SHA-256. [Licenza Python](Sorgenti/vendor/PYTHON-LICENSE.txt). Per ricompilare servono i prerequisiti sopra indicati.

[Note tecniche e test](Sorgenti/README.txt) · [Impronte del pacchetto](SHA256.txt)

## Licenza del progetto

La [licenza](LICENSE.txt) permette di usare, modificare e ridistribuire il codice del progetto e le relative build. Conserva licenza e crediti. Se distribuisci una versione modificata, indica chiaramente che è una versione modificata non ufficiale sia nella pagina di distribuzione sia nel pacchetto e descrivi brevemente le modifiche.

Le autorizzazioni riguardano i contributi originali del progetto. I diritti sui giochi e sui materiali di terzi restano ai rispettivi titolari.

## Verifica facoltativa del traguardo

Con Python 3.12 e le dipendenze in Sorgenti/requirements.txt, indica la cartella della tua copia di Ford Racing 2 del 2004.

~~~powershell
python -B .\Verifica-Staffetta-2981.py "D:\Ford Racing 2"
~~~

Il test legge fr2.exe e simula 448 pressioni delle frecce in Staffetta singola, con 2–9 giri e 1–7 avversari. Controlla la creazione delle 16 riserve per 8 piloti. Per verificare anche la retrocompatibilità, prova separatamente il traguardo con valori da 1 a 10 giri forniti direttamente al motore. I valori concordati in LAN vengono forniti dal test. Per verificare la connessione serve una gara tra due PC.

## Compatibilità delle patch successive

La 25.86 è riconosciuta dalle impronte SHA-256 delle due edizioni. Per le
nuove build di FR2Race21.dll, dopo aver verificato la compatibilità con
l'espansione, includere una sola stringa ASCII terminata da NUL nel binario
della patch, nel formato FR2EXP|251|versione|edizione. Per esempio,
FR2EXP|251|25.91|Public indica una futura build pubblica compatibile.
Usare Private per la privata. La versione numerica deve essere superiore
alla 25.86. Restano obbligatori i controlli sui moduli di base. La stringa
segnala compatibilità e non certifica la provenienza di una DLL.

Se cambiano i dati generati, aggiornare FalconSignature in Package.cs dopo
un'installazione di riferimento. È la SHA-256 delle righe dati del manifest
senza intestazione, Expansion.ini, FR2X82.dll e le voci Extra311, ordinate con confronto
ordinale, unite da LF senza terminatore finale e codificate in UTF-8 senza BOM.
