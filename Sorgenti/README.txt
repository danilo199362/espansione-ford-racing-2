3.1.98
Drift315.h distingue le piste con l'identificativo attivo, comprese le
varianti F/R. La soglia è usata solo nel singolo. Drift316.h usa il
tempo per giro in multiplayer. L'evento 326 conferma il livello scelto
dalla carriera prima del via e restituisce il punteggio richiesto.
test315.c copre i tempi, i livelli, il ritorno su asfalto e FC69.

3.1.97
La registrazione locale usa il flusso della fisica già presente.
I primi 48 campi del CSV mantengono lo stesso ordine. Frequenza indicativa
di 20 campioni al secondo per veicolo, con campioni extra per le marcature.
Per l'analisi usa le righe sample e separa ogni file per processo e race.

native_mode identifica Inseguimento (1), Eliminazione (3), Gara standard
(5) e Duello (8). Staffetta usa native_mode 5 con mode 3.
engine_level è il livello del motore. super_hard legge il selettore
supplementare locale per la modalità attiva. In LAN fa fede l'host.
reverse indica l'inversione nativa. Per i percorsi importati leggi anche
track. control_type identifica il pilota attuale (1 IA, 4 giocatore).
model_id vale 0-34 per le auto del gioco, 100-123 per le importate
e -1 se sconosciuto. slot indica il posto fisico, che può essere riusato.
lap_raw e duel_round_raw sono contatori interni. active_rival vale 1
per il rivale attivo in Duello. path_fraction è la posizione normalizzata
sulla pista. Per il distacco correggi il passaggio da 1 a 0 e confronta
le due vetture allo stesso istante tramite sample_ms.

power_in e power_base sono i moltiplicatori letti prima e dopo la
chiamata alla patch base. power_out è il valore al campionamento
nell'espansione. kmh_in, kmh_base e kmh seguono lo stesso ordine.
Questi valori sono istantanei. Il moltiplicatore di potenza non equivale
alla variazione percentuale di velocità. accel_mps2 è la variazione
della velocità scalare divisa per sim_interval_s, tempo di simulazione
accumulato tra due campioni. Assente al primo campione o alla ripresa.
Per isolare un sorpasso controlla anche acceleratore, marcia, regime,
posizione, rettilineo e possibili urti. test397.c verifica i cinque casi
su dati simulati.

3.1.96
Sorpasso usa TRAFFIC_PACE_PERCENT in overtake19.h per il limite dell'80%.
Il controllo vale anche per spawn46. I test sono in events.c e test91.c.

3.1.94
Package.RearGrip aggiorna nel file temporaneo TYREDATA.DAT solo i
coefficienti posteriori Y17 e Y20 dopo la conversione o in fase di
aggiornamento. Il manifest di conversione resta quello di partenza.
Il manifest di installazione registra i dati corretti. Verifica-aderenza-3194.py
controlla i valori, il file completo e la copia originale.

3.1.93
Generazione/dials26.py include il bordo destro e inferiore delle ombre
e ricostruisce il fondo sotto il vecchio 10. LocalAssets.cs usa lo stesso
generatore anche negli aggiornamenti rapidi. Package.cs verifica i dati
prima di sostituire i quadranti e aggiorna per ultimo il manifest.
Verifica-contagiri-3193.py controlla le due viste e le scale delle 24 auto.

3.1.92
Directions314.c conserva la tabella di Turbo e Staffetta quando HIGH.UI
inizializza la pagina dei record. Solo per i giri qualificati di una
scheda Ford Challenge usa l’inserimento originale nella tabella dedicata.
layout84.py limita la copia della classe a cinque righe da 12 byte.
Check314.c verifica i due menu, le 30 piste e i due sensi. test392.c
verifica la persistenza su disco in una cartella temporanea. check96.py
verifica ordinamento e lettura con il motore x86. I test su Sorpasso
restano in Check314.c e test315.c.

3.1.91
Drift315.h aumenta del 20% il limite della 3.1.90 espresso in centesimi.
Il calcolo avviene una sola volta sul limite della prova in singolo
e sul limite del giro in multiplayer. test315.c confronta 57 lunghezze
a quattro difficoltà e verifica Ovale 1, Lost Village e Bay Bridge.

3.1.90
Collection311.c ammette le schede di Drift della carriera e salva la
classifica senza modificare i bit di vittoria della Collezione. Per
Sorpasso lo stesso criterio è in Directions314.c, che richiede anche
la frase originale del gioco quando la nuova riga entra in classifica.
events.c prepara i dati per HIGH.UI anche senza passare da RCRES.
Check314.c simula le 12 sfide su tre livelli e rilegge i file temporanei.
test315.c controlla la richiesta diretta della tabella dei punti.

3.1.89
Drift315.h calcola il tempo Drift in centesimi. Drift316.h usa la stessa
funzione per ogni giro multiplayer. test315.c verifica anche FC07.
Package.cs applica Mesh.Falcon389 dopo la conversione o in aggiornamento.
Il modello X21 della Falcon usa due gruppi RIGHT_EXHAUST per livello.
Il convertitore precedente svuotava solo quello interno. Il passaggio
finale rimuove i quattro fotogrammi residui in ciascuno dei due livelli.
Verifica-scarichi-2987.py controlla anche i nomi ripetuti nella gerarchia.

Ford Racing 2 / Espansione DLL 3.1.4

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


In Turbo ogni vettura dispone di una riserva di 20 secondi per giro.
Il quadro visualizza 16 tacche da 1,25 secondi ciascuna.
turbo38.h gestisce il consumo, la spinta e la barra. events.c conta i
passaggi sul traguardo e legge il tasto locale, registrato nel replay
oppure trasmesso dalla patch in LAN. test77.c simula nove giri con otto
piloti e controlla i consumi a 30, 60 e 120 aggiornamenti al secondo.
test301.c verifica la barra nelle visuali di gara e nello schermo diviso.

Per installare o aggiornare questa versione consulta LEGGIMI.txt oppure
INSTALL_EN.txt nella cartella principale. Seguono le note storiche.

Ford Racing 2 / Espansione DLL 2.9.94 per Patch 25.2 - 25.8

La 2.9.94 migliora la guida del fantasma in Staffetta. Segue la linea
del circuito, adatta altezza e inclinazione al fondo e rallenta prima
delle curve. La freccia gialla ha tratti di spessore doppio.
Il limite di 140 km/h e il tempo del cambio restano invariati.

Per aggiornare, chiudi FR2 e salva le impostazioni. Rimuovi la vecchia
espansione con il suo installer. Mantieni la patch di base, installa la
2.9.94 e ripristina le impostazioni. In LAN usa la 2.9.94 su tutti i PC.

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
rimane sulla sua auto al cambio. In LAN usa la 2.9.94 su tutti i PC.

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
I modelli con una sola vernice conservano quella. In LAN usa la 2.9.94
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

Per aggiornare dalla 2.9.83 chiudi il gioco
e salva Expansion.ini. Disinstalla la vecchia espansione con il suo
installer. Mantieni la patch di base, installa la 2.9.94 e ripristina le
preferenze. Usa la stessa versione su tutti i PC della partita LAN.

Rimangono le correzioni della 2.9.0 per il traguardo in Staffetta e per
i coni sui tre circuiti di Colonial Run e City Highway in entrambi i sensi.

Dalla versione 2.8.9

Le 18 scie del Turbo sono lunghe il doppio e si muovono a velocità
doppia rispetto alla 2.8.8. Lo spessore resta invariato. Il centro
della strada rimane libero in singolo, in LAN e a schermo suddiviso.
La spinta, la durata del Turbo e la calibrazione delle auto restano
invariate. Usa la 2.9.94 su tutti i PC della partita LAN.

Dalla versione 2.8.8

Sui tratti asciutti di cinque circuiti stradali importati sparisce la
scia d'acqua artificiale in entrambi i sensi. I guadi restano bagnati.
Su Giappone C sono corretti i limiti di visibilità delle chiome in due
zone e le foglie sono visibili anche dal lato opposto. Nessuna nuova
texture. La calibrazione dei veicoli e l'aderenza restano invariate.
Usa la 2.9.94 su tutti i PC della partita LAN.

Dalla versione 2.8.7

Calibrazione individuale di 22 auto importate fra Classiche, Moderne,
Prestazioni e Fuoristrada. La 2.8.7 usa i dati di FR3 per distinguere i
modelli e i valori della rispettiva classe FR2 per limitarne le prestazioni.
Le auto originali, Model A e Model T conservano il comportamento precedente.
Rimuovi l'espansione precedente con il suo installer e installa la 2.9.94
su tutti i PC della partita LAN. Conserva una copia di Expansion.ini.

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
Rimuovi l'espansione precedente con il suo installer e aggiorna tutti i PC.

Dalla versione 2.8.4

Le 18 scie del Turbo hanno spessore doppio. Posizioni e durata sono invariate.
Solo sui tracciati importati, FR2 usa per ogni ruota i valori originali
di attrito e resistenza di FR3. L'installer crea FR2Mod/Terrain284.dat
da DATA/ASCII/SURFACE.DAT, TRACKS.DAT e dai materiali locali del 3.
Non usa i profili Guida. Il motore fisico e gli pneumatici restano quelli
di FR2 con la taratura dell'espansione. In LAN aggiorna tutti i PC.
Per aggiornare rimuovi la vecchia espansione con il suo installer.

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

Se usi già la patch 25.2, 25.3, 25.4, 25.5, 25.6, 25.7 o 25.8, mantienila. Salva Expansion.ini, rimuovi la
vecchia espansione con il suo installer e installa la 2.9.94. Ripristina
le preferenze e usa la stessa versione su tutti i PC in LAN.

Staffetta usa i giri scelti nelle opzioni di gara. In LAN sceglie l'host.
In singolo il minimo è di due giri.
Per aggiornare, salva Expansion.ini, rimuovi l'espansione precedente con
il suo installer, mantieni la patch 25.2, 25.3, 25.4, 25.5, 25.6, 25.7 o 25.8, poi
l'espansione 2.9.94. Ripristina le preferenze e aggiorna tutti i PC in LAN.


La Capri Mk I RS2600 conserva i rapporti e la curva di coppia. A pieno
acceleratore il cambio automatico ora consente la scalata quando il regime
previsto nella marcia inferiore scende sotto 4250 giri/min. Rimangono
500 giri/min di margine rispetto al passaggio alla marcia superiore.

In Staffetta, in singolo, a schermo diviso e in LAN, le riserve vengono
sorteggiate nella classe scelta. Con Diversi si usano modelli distinti
quando possibile. Ogni pilota evita di ripetere la sua auto iniziale se
ci sono almeno tre modelli. Con due modelli si alternano le due auto.
Il limite di 11 modelli complessivi, incluse le auto iniziali, mantiene
il carico entro il massimo precedente. Usa la 2.9.94 su tutti i PC in LAN.


L'installer contiene solo il modulo FR2Mod/FR2X82.dll come codice
aggiuntivo del gioco. Non distribuisce né installa i plugin della patch.
La 25.2 espone host251.h. L'espansione registra catalogo, eventi,
layout aggiuntivo, piste e modalità. Per ciascun modello visibile,
visual200.h gestisce il dettaglio delle importazioni e chiede alla
patch la posa da disegnare. Il modulo LAN è lo stesso con e senza 2.9.94.

La copia in Patch251 contiene i file condivisi necessari per compilare
in autonomia. Per una build diretta di sviluppo puoi impostare
FR2_PATCH251_SRC sulla cartella Sorgenti della patch 25.2.
Per una prova isolata Compila.ps1 usa sempre la copia inclusa.
Non occorre il gioco per compilare. Il file
build.py genera in una cartella temporanea anche due librerie di test
della LAN che non entrano nella distribuzione. testVisual200.c esercita
l'interfaccia e il filtro con un registro simulato. layer.py controlla
la composizione a quattro indirizzi. L'installer verifica l'identità
dei file della patch prima e dopo l'operazione.

MODIFICHE DELLA 1.50

Dalla 1.49 cambiano FR2X82.dll, FR2Mod21.asi e il manifesto.
menu150.py conserva l'identificatore del percorso confermato fino
al ritorno alla selezione. Recupera i pulsanti dalla schermata nuova
e verifica la scheda nella tabella dei tracciati visibili prima di
richiamare la selezione del gioco. Il caricamento della gara e il
cambio di modalità annullano il ripristino. check150.py viene eseguito
da verify83.py con fr2.exe del 2004. Per la frenata aggiunta a Harbour
Side inverso vedi ENG_AR149 in pacific141.h e SIMULAZIONI.txt.

MODIFICHE PRECEDENTI DELLA 1.49

L'aggiornamento dalla 1.48 modifica FR2X82.dll, il manifesto e tre
file per ciascuna variante ENGAF ed ENGAR. Harbour149.cs controlla
le impronte dei dati, ricentra gli oggetti nel database 3DOBJDB.BIN,
aggiorna i volumi in 3dobjs.xbx e compensa lo spostamento nei vertici
di 3dobjsp.xbx. Le trasformazioni sono applicate in preparazione su
copie temporanee, sia in aggiornamento sia in installazione pulita.
L'installer conserva i dati di ripristino e verifica il risultato.

Il profilo ENGAF in pacific141.h distingue i due sensi tramite il
verso del percorso con 225 punti. In senso normale usa la chiusura
della linea per la prima frenata, come JAPCF normale. Le coordinate
negative in avvicinamento al traguardo valgono solo su questi due
profili. I 60 m di anticipo sono attivi solo se la velocità supera
la soglia di avvicinamento.

La 1.48 riconosce anche JAPAF normale (308 punti) ed ENGCF normale
(228 punti). Aggiunge una zona per ciascuna pista e altre quattro su
ENGBF, una in senso normale e tre in senso inverso. La selezione del
verso avviene al caricamento. I parametri sono in pacific141.h.

La 1.47 riconosce JAPCF inverso con 256 punti tramite JAP_CR147.
Le cinque nuove zone usano distanze crescenti dopo l'inversione e
terminano prima del traguardo. La chiusura della linea resta disattivata
per JAPCF inverso.

L'evento 30 inizializza pacific141.h
dopo l'inversione della traiettoria. L'evento 9 verifica il controllo IA,
il posto in griglia, il contatto col terreno e il verso di marcia.
Le distanze seguenti sono misurate lungo la traiettoria in piano.

La tabella zones141 in pacific141.h specifica per ciascuna zona inizio,
punto obiettivo e rilascio in metri, velocità in km/h e due decelerazioni
in m/s². Il primo parametro di decelerazione definisce la velocità
prevista in avvicinamento. Il secondo limita la correzione per passo.
Nelle curve adiacenti si seleziona la zona dopo la proiezione sulla linea.

La 1.51 identifica ogni tracciato tramite nome, verso e numero di punti.
OVAL2F e PACCF hanno entrambi 253 punti. La tabella courses143 li
distingue anche in senso inverso. Nei primi 161 m di OVAL2F inverso,
la 1.46 ha rimosso la zona con obiettivo 105 km/h a 40 m e la logica
dedicata alla distanza dal muro. Rimane il comportamento base dei bot.
Il riepilogo F9 in Expansion-score.txt segue la diagnostica locale.

testPacific141.c copre le 61 zone a 30, 60 e 120 Hz e verifica il
rilascio, il controllo dei bot e la protezione dei giocatori.
Per la prova longitudinale con dati F9 vedere SIMULAZIONI.txt.
Package.cs riconosce i moduli pubblici e privati della 25.2 tramite SHA-256.
verifica_coppia.py controlla i file della patch richiesti dall'espansione.
I file della patch sono esclusi dal manifesto della 2.9.94.

La 1.4 corregge in fase di installazione il raggio al punto 300 di PACBF.
Il raggio deriva dalla circonferenza passante per i punti 299, 300 e 0
nel piano XZ. check14.py verifica la geometria e la differenza puntuale.
Package.cs applica la correzione in staging su prima installazione, copia
manuale e aggiornamento. Conserva il backup di partenza e aggiorna solo
i file necessari e il manifesto. Nella sola 1.4 le DLL erano quelle della 1.3.

La 1.2 modifica solo il parametro di verifica TRACK BASE a 44c3d8.
Il percorso caricato a +900c seleziona la soglia per le piste importate.
Il controllo nativo 43c500 rimane attivo. check12.py simula il totale
conteggiato prima del confronto e verifica i due limiti in blocchi da
256 byte, incluso il caso PACAF di 967 KB, su host e client. Il test
non esegue il rendering. Per ripetere la prova reale selezionare PACAF
in LAN, due piloti e sei bot. In DEBUG.LOG controllare TRACK BASE.

La regia introdotta nella 1.1 (HOOKS12 in layout84.py) interviene sulla scelta della
zona di ripresa e sul passaggio alla telecamera attiva. Con un percorso
importato e la regia automatica attiva, fuori dalle sequenze prestabilite,
il gioco cerca la propria telecamera CHASE nel gruppo 30003. Ogni regista
usa la propria vettura. Il codice non riscrive le zone della pista.
check11.py viene eseguito da verify83.py su quattro indirizzi di carico.
Controlla il codice x86 con oggetti simulati, senza rendering Direct3D.
Per il controllo visivo, concludere una gara e provare anche il ritiro
in Tecniche di guida. Lasciare aperti per alcuni cambi di settore i
risultati, i Record e il menu finale. Riprovare su un tracciato originale.

In layout84.py la classe effettiva dell'host (evento 198) decide la
visibilità e la selezione sul client. La classe interna 1 usata per
caricare le due storiche resta invariata. check84.py, eseguito da
verify83.py, verifica il titolo a destra, la selezione e il ritorno
alla classe su quattro indirizzi di caricamento con interfaccia simulata.

Prima della 2.9.94 disinstalla le espansioni precedenti. Per la nuova
installazione servono la patch 25.2 e i dati locali di FR3.

0.99 - verify83.py include check99.py per la selezione del tracciato,
le due chiamate di caricamento (con funzioni grafiche simulate), il
cursore del verso e il blocco dei comandi del client. Il test copre
entrambi i ruoli, le 26 varianti e il ritorno alle piste di serie.
check100.py verifica contatore, disegno e collisioni. testRetire100.c
verifica il ritiro delle vetture e dei fantasmi della Staffetta.

layout84.py allinea la fila a quattro modalita' e i collegamenti orizzontali.
verify83.py include check983.py per verificare in emulazione le coordinate,
il ritorno al singolo e la navigazione circolare del menu multiplayer.

Colors07.cs associa le miniature ai colori di gara. LocalAssets.cs applica
la corrispondenza solo ai file MATRIX e CARS dopo la verifica dei dati.
garage.h risolve la tinta del pilota attivo anche durante la creazione
della griglia. testCycles982.c simula pressioni consecutive e cambi di
giocatore sui 18 modelli a quattro tinte. verify83.py include check982.py
per il passaggio da una tinta alla successiva nel codice PC 2004.
I due test simulano le chiamate grafiche senza aprire il gioco.
Per verificare le quattro tinte della Sierra e della Capri nelle tre
serie di immagini di menu dopo aver installato la 2.9.94, esegui

    python -B verifyMenu981.py "D:\Giochi\FR2"

Compilazione su Windows x64 con Python 3.12 e .NET Framework 4.8.
Dal terminale aperto in Sorgenti

    python -m pip install -r requirements.txt
    python -B build.py

La build usa Zig per i moduli x86, esegue i test x86 inclusi e compila il pacchetto
x64 con il compilatore C# di .NET Framework. Rigenera sia le cartelle DLL
sia l'installer. Non richiede gli eseguibili dei giochi. Per la verifica
opzionale in emulazione su quattro indirizzi di caricamento

    python -B verify83.py "D:\Giochi\FR2\fr2.exe"

Per confrontare i moduli compilati con le versioni accettate
dall'installer, esegui da Sorgenti

    python -B verifica_coppia.py "..\..\FR2 - Patch DLL 25.2 pubblica"

Test di rete locali dalla cartella Sorgenti della patch 25.2

    python -B loop100.py

    python -B loop97.py
    python -B loop214.py

Il test avvia processi x86 separati con un catalogo sintetico. Verifica
due partecipanti con zero e sei bot, quattro con la stessa auto importata
e quattro colori distinti, e otto partecipanti senza bot.
loop214.py controlla l'assegnazione sulle auto originali anche invertendo
l'ordine dei piloti e simulando un colore locale errato.
testPaint98.c verifica i 24 modelli, gli abbinamenti a schermo diviso
e l'assegnazione delle texture. Per controllare anche la presenza dei file,
avvia il test compilato con argomento files dalla cartella FR2 espansa.
check98.py esercita in emulazione la tabella delle risorse e il passaggio
del descrittore al costruttore grafico, con ritorno all'auto originale.
Il formato della 0.98 richiede la stessa espansione su tutti i PC.
race/shared97.h definisce le strutture comuni. Gli indirizzi del catalogo
sono locali alle DLL del PC. Fra PC passano gli indici dei veicoli e
del tracciato, il seme della scelta, le pose e lo stato del cambio.
testRelay97.c verifica le 56 combinazioni in singolo, il riordino dei piloti, i timer e il riavvio.
check97.py e check91.py sono eseguiti da verify83.py. Testano i menu,
il trasferimento della selezione del tracciato e 16 attori di riserva.
Per la resa grafica e le latenze reali resta necessaria una gara su due PC.

FR2004.txt, Expansion.txt e calls.map sono differenze rispetto ai dati
della patch 25.2. layer.py genera solo gli interventi aggiuntivi.
register251.h li invia alla patch e registra le banche audio.
events.c registra il catalogo tramite l'interfaccia fornita dalla base.
Lo stesso modulo funziona con entrambe le edizioni.
Nessuna registrazione audio aggiuntiva viene fornita da questo pacchetto.

Il convertitore usa i file dei giochi soltanto all'installazione.
MenuLocal.cs, PaintLocal.cs e Generazione/generate.py generano gli asset.
LocalAssets.cs convalida i dati prima e dopo la trasformazione. Il file
manifest.txt elenca destinazione, input, hash iniziale e hash atteso.
I prefissi 0, 1 e 2 indicano FR2, FR3 e conversione intermedia.
Il file Visibility.json seleziona i campi sui quali applicare le regole
di visibilità. Le coordinate e la geometria sono lette dai file locali.
La copia di CPython in vendor è usata solo come strumento temporaneo.
Le opzioni di rete e il rendering comune restano nella patch.
Il file Config.ini appartiene alla base. La 2.9.94 genera Expansion.ini.
L'installer accetta le versioni distribuite della DLL 25.2 tramite SHA-256.
I moduli ricompilati con altre impronte richiedono una verifica dedicata.

Riga di comando, esempio con cartelle locali

    Installa-FR2-Espansione-DLL-2.9.94.exe --install "D:\FR2" "D:\FR3"
    Installa-FR2-Espansione-DLL-2.9.94.exe --prepare "D:\FR2" "D:\FR3" "D:\nuova"
    Installa-FR2-Espansione-DLL-2.9.94.exe --remove "D:\FR2"

Usare --install oppure --prepare. Codice di uscita 0 per riuscita,
1 per errore e 2 per argomenti non validi.

La 0.83 ha introdotto menu83.py per identificare i nove operandi che esprimono
indici della tabella di testo e per distinguere le auto aggiunte tramite
Event(63) nei sette controlli del garage. Il plugin calcola gli indici
al caricamento. Il codice in memoria resta specifico di FR2 PC 2004.
verify83.py riproduce la lettura errata della 0.82 e verifica la
correzione con la funzione di lettura del gioco. Simula le risposte del
garage. test83.c verifica separatamente la funzione reale con i 24 modelli.

La 0.98 usa un unico intervallo di 60 m in overtake19.h e pass39.h per
griglia, distanza di sicurezza tra bot e reinserimento in Sorpasso.
test77.c controlla la spaziatura anche a cavallo del traguardo.

opponents85.h e layout84.py estendono la lista dei candidati solo nella
scelta mista in singolo. Il sorteggio resta quello di FR2. test83.c usa
una tabella di prova locale e controlla la lista anche con TAB. check85.py
confronta il sorteggio nativo con una simulazione su 256 griglie per base.

La 0.84 aggiunge layout84.py per la griglia, il limite delle risorse e i
richiami delle miniature. screen84.h cerca nella lista delle immagini
gestite dal gioco. Non conserva riferimenti dopo il rilascio.
verify83.py comprende anche check84.py e controlla la navigazione 5x3,
le celle vuote al cambio categoria e i limiti del gestore grafico.

Balance84.cs legge balance84.csv dopo la verifica dei file generati.
Modifica esclusivamente TORQUE_MODIFIER nei blocchi X della copia
temporanea di ENGDATA.DAT. Per ripetere l'analisi di taratura usare una
copia con l'espansione 0.83 e una cartella di FR3. Esempio

    python balance84.py "D:\FR2-083" "D:\FR3"

Il comando riscrive il CSV dei coefficienti nella cartella sorgente.
L'indice di spinta e' una stima relativa basata su coppia massima,
rapporto finale, media geometrica dei primi due rapporti e masse
dichiarate. Non misura lo 0-100 e non simula gomme, attrito o aerodinamica.
I rapporti di coppia dei 26 modelli comuni con dati confrontabili sono
raggruppati per classe. La stima tiene conto della posizione del modello
nella classe FR3. Non aumenta la coppia rispetto alla 0.83. Le due
Storiche non hanno un gruppo di confronto nel gioco originale.

Bilanciamento 0.87

Balance87.cs applica balance87.csv ai soli profili X dopo Balance84.
L'installer controlla i valori precedenti e si ferma se non coincidono.
I due file di gioco richiesti per la prova di confronto devono provenire
da installazioni separate dell'espansione. Per rigenerare i dati servono
una copia 0.86 e i dati di FR3. La compilazione usa i CSV gia' pronti.

    python -B balance87.py "D:\FR2-086" "D:\FR3"
    python -B estimate87.py "D:\FR2-086" "D:\FR3" > estimate87.csv
    python -B check87.py "D:\FR2-086" "D:\FR2-087"

balance87.py scrive balance87.csv, comparison87.csv e speed27.inc.
Confronta 28 profili nativi con massa e rapporti espliciti. Verifica
curve motore e regime massimo delle 24 importate rispetto a FR3.
Le righe Xnn di comparison87.csv indicano la 0.86 e Xnn_87 la 0.87.
Le colonne first, second e third stimano la spinta per kg alla ruota.
geared_kmh e' la velocita' teorica al limitatore in ultima marcia.
ref_mph e' il riferimento del profilo usato nel gioco. clock87.inc
conserva i riferimenti precedenti per il tempo di Sorpasso.

estimate87.py confronta il tempo ideale nelle fasce 30-100, 100-160 e
160-215 km/h. Ogni 5 km/h usa la marcia con piu' spinta disponibile.
100 indica il tempo mediano delle originali della classe. Un numero
inferiore indica un tempo minore. Ignora perdite di aderenza, cambiata
e resistenze. I risultati sono stime da confrontare con la telemetria.
check87.py verifica le modifiche byte per byte ai due DAT installati.

Audio motori 0.88

Engine88.cs legge CAR_SOUND_TYPE da CARDATA.DAT, i profili da ENGSND.DAT
e le registrazioni PCM mono da SND. Controlla i 7 banchi identici e
ricompone gli altri 4 in ordine FR2 mantenendo i campioni a 22 o 44 kHz.
La tabella in Engines88.dat contiene la firma FR88 e 24 record da 296
byte. engine88.h costruisce profili separati da 0x240 byte per le sole
vetture importate. Gli effetti accessori come vento e cambio restano
quelli di FR2. I profili vengono associati nel garage, prima della fase
di caricamento dei veicoli, comprese le riserve della Staffetta.
register251.h e layer.py estendono a 226 le voci audio nella memoria di gioco.
I 20 nuovi campioni usano gli indici 206-225 e il gruppo volume motore.
Le descrizioni dei banchi 26-29 sono usate solo dal caricatore delle auto.

Verifiche opzionali da Sorgenti dopo l'installazione

    python -B check88.py "D:\FR2" "D:\FR3"
    python -B loader88.py "D:\FR2"
    python -m ziglang cc -target x86-windows-gnu -O2 -mstackrealign test88.c -luser32 -o test88.exe
    .\test88.exe "D:\FR2\FR2Mod\Engines88.dat"

check88 confronta i 120 abbinamenti PCM e i parametri motore.
loader88 emula il caricatore del 2004 con griglie miste e simula le
chiamate a DirectSound. test88 verifica sia i profili individuali sia
il ritorno ai suoni precedenti. Per giudicare il mix serve una gara.

Per la LAN e la frenata dei bot vedere i sorgenti della patch DLL 25.2.

Versione 0.98
overtake19.h limita al 92% del ritmo del giocatore la velocita' del traffico, incluso il reinserimento.
relay49.h mantiene i due inseguimenti e proietta la freccia sullo schermo.
layout84.py registra due spazi riutilizzabili per pilota. swap57.h aggiorna i due
slot della fisica senza modificare il cruscotto quando cambia il computer.
test91.c verifica il ritmo e la scia a 30, 60 e 120 Hz. testModels91.c
usa slot simulati. verify83.py include check91.py per il caricamento
delle quattro riserve con indirizzi di memoria diversi.

check93.py verifica la chiusura di Sorpasso a obiettivo raggiunto e a tempo scaduto, incluse richieste duplicate e altre modalita'.

Il punteggio di Sorpasso e' 100 per sorpasso piu' 50 per ogni pulito.
clean19 misura la serie attiva, cleanTotal95 tutti i puliti della prova.
test77.c verifica punteggi, penalita', riepilogo e azzeramento.
check95.py verifica il cruscotto invariato e le sei righe dei risultati.
check96.py verifica il tempo corretto nei Record di Sorpasso.
Nelle sole tabelle di Sorpasso il campo dei tempi sul giro (indice 1)
resta riservato ai record precedenti. Il nuovo tempo usa l'indice 4.
Formato, dimensione e checksum dei salvataggi restano invariati.


Geometria 2.1.1
Mesh.cs trasferisce le carrozzerie senza scalarle. wheels28.py adatta
le ruote animate di FR2 alle misure visive di FR3. geometry211.py usa
nove sfere per veicolo, con quattro coppie simmetriche e una centrale.
Le tabelle hubs60.h e positions64.h riportano mozzi ed effetti luminosi
nelle coordinate locali dei nuovi modelli. La patch base resta invariata.

Guida 2.1.2
Generazione/handling212.py legge i profili di FR3 durante l'installazione.
L'espansione crea FR3INFO.DAT nella cartella DATA/ASCII/CARS. La DLL usa
24 profili indipendenti. Il volante ha una curva dedicata. Tastiera e pad
condividono una curva. Il generatore limita la risposta di FR3 secondo
le curve di FR2 e calcola il passo dai quattro mozzi del modello.
La massa di ciascun elemento e la zavorra sono normalizzate alla massa
complessiva della 2.1.1. La versione 2.9.94 conserva invece il gruppo sospensioni
della 2.1.1, comprese barre, escursione e leveraggi. I giri, i rapporti, la curva longitudinale,
i coefficienti comuni di aderenza, i raggi, la massa rotante, gli angoli
aerodinamici e la resistenza restano invariati. La tenuta laterale segue
la tabella originale FR3. Il cambio conserva la conversione di compatibilità
QUAIFE in TORSON. Le opzioni esclusive del motore FR3 restano escluse.

Controllo opzionale dei fanali posteriori
Dalla cartella Sorgenti, con una copia locale di FR2 con espansione
e i dati di FR3, esegui
python -B lenses295.py "<cartella FR2>" "<cartella FR3>"
Il controllo confronta i punti luce con le lenti e la carrozzeria
senza scrivere nei giochi. La Model T mantiene i punti originali FR3.
testLights295.c copre le commutazioni delle luci e checkLights295.py
verifica la proiezione e i colori nella routine del gioco 2004.

Verifica della Staffetta 2.9.94
rotation296.h prepara le sequenze per posizione nella stanza. paint98.h
assegna le vernici. exchange296.h prepara le carrozzerie e riutilizza
i due spazi già registrati per pilota, con i rispettivi fanali e ruote.
testRotation296.c simula nove giri con le 13 Moderne, con entrambe
le scelte di veicoli, da due a otto partecipanti, incluse le diverse
disposizioni dei posti in LAN. Il test usa dati simulati per la grafica.
Verifica la distribuzione delle vernici, omette gli aggiornamenti visivi
dei fantasmi ai cambi pari dopo la registrazione e simula salti di due
cambi nella replica. cycles985 controlla anche le classi da 2 a 13 modelli
in gare da 2 a 9 giri. Compila.ps1 esegue questi controlli in fase di build.

Verifica grafica 2.9.7
Generazione/trim297.py abbina i due stati della ruota sullo stesso
mozzo e compensa la differenza di origine locale. Recupera le sezioni
fisse posteriori X06 e X10 nei primi due livelli di dettaglio. Il terzo
le contiene già. Per controllare i dati dopo l'installazione esegui
python -B Verifica-cerchi-297.py "D:\FR2" "D:\FR3"
python -B Verifica-fanali-295.py "D:\FR2" "D:\FR3"

Controlli dei fari anteriori
front298.py calcola i punti delle lenti dal gioco locale. lights63.h
prepara la lista per il motore di FR2 senza cambiare la forza della luce
della pista. verify83.py include le prove del trasformatore del gioco
con nove orientamenti e cinque intensità per le otto vetture aggiornate.
Per il controllo geometrico esegui
python -B Verifica-fari-2984.py "D:\FR2" "D:\FR3"

Model A 1931, versione 2.9.81
La 2.9.81 usava le posizioni originali di FR3. La 2.9.94 le adatta alle lenti.
Verifica-fari-2984.py confronta le coordinate nella DLL con quelle dei dati
locali e controlla la visibilità su tre livelli di dettaglio da 21 angoli.

Cerchi 2.9.82
Il passaggio rims2982.py sostituisce le ruote provvisorie dopo
l'adattamento dei mozzi. Mantiene gli indici dei nodi e le animazioni FR2.
Recupera geometria, normali, strisce di triangoli e coordinate UV da FR3.
Per Model A e Convertible 1946 aggiunge le texture mancanti in coda agli
archivi locali, senza cambiare gli indici dei materiali esistenti.
Per verificare le quattro ruote a tre distanze e tutte le vernici esegui
python -B Verifica-cerchi-2982.py "D:\FR2" "D:\FR3"

Fari anteriori 2.9.94
classic2983.py recupera il materiale e la texture delle lenti accese dai
file locali dopo il passaggio sui cerchi. front298.py calcola i centri e
le profondità sui tre livelli della carrozzeria. Questa calibrazione supera
la precedente regolazione della Model A. Per verificare la DLL e i modelli
esegui dalla cartella del pacchetto
python -B Verifica-fari-2984.py "D:\FR2" "D:\FR3"

Il rapporto Verifica-fari-2.9.83.csv misura la distanza sullo schermo
tra centro del vetro vicino e punto luce. Simulazione a 1920x1080 con
la proiezione dell'edizione 2004, distanze di 5, 10 e 20 m, altezza di
45 cm sopra il faro e angoli da -60 a +60 gradi a passi di 15 gradi.
Il rapporto descrive l'allineamento geometrico. La resa grafica finale
dipende dall'inquadratura, dal circuito e dal gioco.

sport2983.py converte solo i fari anteriori dei modelli X13-X20 e X22-X23.
dials26.h assegna a X16 una copia del quadro MODERN_STYLE_240_10 con scala FR100 a 8.000 giri.
Il test testClassic262.c controlla i due contagiri e il quadro di origine.
Per il controllo dei dati aggiornati usa il comando seguente.
python -B Verifica-contagiri-2983.py "D:\FR2" "D:\FR3"

Mustang GT-R 2004 (X22)
front298.py calcola i quattro vertici centrali dai due livelli di dettaglio
attivi. lights63.h regola l'alone di X22 nella copia temporanea dei punti
luce. Verifica-fari-2984.py verifica la geometria e i dati in uso.

Verifica 2.9.94
Generazione/rail986.py interviene su 47 vertici per direzione nei settori
245 e 256. visibility285.py esegue il controllo delle impronte prima e
dopo il raccordo. recovery986.h controlla gli stati fisici anomali solo sui
tracciati importati. testRecovery986.c verifica le soglie, le competenze
di host e client e la temporizzazione di Invio. Il test usa dati simulati.

Verifica 2.9.87
Generazione/flames987.py converte i fotogrammi durante l'installazione.
flames987.h legge il segnale di rilascio, senza scrivere sulla fisica.
testFlames987.c simula cambi, visuali multiple e soglie del motore.
Verifica-scarichi-2987.py confronta i 24 modelli installati con FR3.

Verifica 2.9.88
mustang988.h distingue le visuali di guida dalla vista posteriore.
player988.h legge i comandi locali dopo lo scambio del veicolo.
testRelay988.c controlla i cambi lato host e client, i due scarichi
o lo scarico singolo, i rilasci brevi e le visuali già commutate.

Verifica 2.9.89
liveExhaust299.h collega la sequenza a entrambi gli scarichi della Indigo.
testIndigo989.c controlla la soglia, il riutilizzo delle riserve,
i livelli di dettaglio e la disattivazione al cambio successivo.

Verifica 2.9.9
liveExhaust299.h usa il modello attivo per Indigo, Ford GT e Focus X17.
testExhaust299.c verifica due scarichi sulla GT e uno sulla Focus,
otto cambi in singolo, LAN e schermo suddiviso e due livelli di dettaglio.

Verifica 2.9.91
liveExhaust299.h limita i fotogrammi ai soli scarichi presenti sul veicolo.
testExhaust2991.c verifica la GT90 Concept e la FR200 in singolo, LAN
(host e client) e schermo suddiviso. Copre otto cambi, entrambi i livelli
di dettaglio, le soglie, i quattro fotogrammi e lo spegnimento.

Verifica 2.9.92
panel2992.h aggiorna strumenti, geometrie e indicatori al cambio auto.
testPanel2992.c controlla 96 cambi di quadro in singolo e in LAN, km/h
e mph, passaggi ripetuti e caricamenti incompleti. Verifica-contagiri-2992.py
verifica le scale sui dati installati e il file Contagiri-2.9.92.csv.

Verifica 2.9.93
liveExhaust299.h collega gli otto elementi laterali della X22 alla vettura
attiva. testMustang2993.c verifica gli otto cambi in singolo, LAN e schermo
suddiviso, le soglie, i due livelli di dettaglio e la fine della sequenza.

Verifica 2.9.94
guide2994.h usa la linea caricata da FR2 e interroga il terreno con una
cache separata. In assenza di contatto ricava quota e pendenza dal giro
registrato. Se la linea manca, resta disponibile la traiettoria registrata.
testGuide2994.c simula entrambi i sensi, pendenze, frenate, perdita di
contatto, scambio LAN, riavvio e freccia a 30, 60 e 120 Hz.

Test facoltativo su installazione italiana aggiornata, senza avviare il gioco
python -B check312.py "C:\Percorso\Ford Racing 2"
Lo script usa i moduli in requirements.txt ed esegue in emulazione le
routine dei nomi e della scelta del dettaglio sui dati installati.
