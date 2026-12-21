# FR2 - Espansione DLL 3.1

**[Download the latest release](https://github.com/danilo199362/espansione-ford-racing-2/releases/latest)** · [All releases](https://github.com/danilo199362/espansione-ford-racing-2/releases)

Choose the installer under **Assets** to play. To rebuild this version, extract **Source code (zip)** and run `.\Compila.ps1 -Verifica` in PowerShell.

[Release notes and upgrade instructions](RELEASE_NOTES.md)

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
trasmette la fase della fiammata agli altri giocatori. Usa la 3.1
su tutti i PC. Il comportamento dei bot resta invariato. La 3.1
mostra la barra del Turbo in alto a sinistra anche nella visuale
interna, con la stessa indicazione della carica della visuale esterna.
La 3.1 mostra la freccia di Staffetta anche nella visuale interna. In LAN
l'host sceglie la classe Stock Car e ogni pilota può scegliere il colore.
La stessa classe resta valida per tutti i cambi, inclusi quelli dei bot.
Per le prove in LAN usa la stessa patch e la 3.1 su tutti i PC.

1. Chiudi il gioco. Se necessario aggiorna prima la patch della stessa edizione.
2. Avvia Installa-FR2-Espansione-DLL-3.1.exe e scegli la cartella con fr2.exe.
3. Dalla 2.9.94 alla 3.0.9 puoi lasciare vuota la casella di Ford Racing 3. Alla prima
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
rimane sulla sua auto al cambio. In LAN usa la 3.1 su tutti i PC.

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
I modelli con una sola vernice conservano quella. In LAN usa la 3.1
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
invariate. Usa la 3.1 su tutti i PC della partita LAN.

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
Usa la 3.1 su tutti i PC della partita LAN.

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
il carico entro il massimo precedente. Usa la 3.1 su tutti i PC in LAN.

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

Con due copie separate del gioco puoi confrontare le curve della 2.2 e della 3.1. Il controllo legge i file installati senza avviare il gioco. Verifica gli angoli, la risposta ai comandi e il ritorno al centro. Confronta anche i file della fisica e dei motori.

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

[Misure per le 24 auto](Misure-2.1.1.csv) confronta la 2.1, FR3 e la 2.1.1. Passo, carreggiate e dimensioni delle carrozzerie nella 3.1 sono quelli della 2.1.1. Le misure in metri sono ricavate dalla carrozzeria al dettaglio massimo, inclusi i gruppi ottici spenti. Passo e carreggiate sono misurati tra i centri dei mozzi. L’altezza indica l’ingombro verticale della scocca, esclusa la distanza da terra. Sono misure dei modelli di gioco.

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
Get-FileHash -Algorithm SHA256 -LiteralPath '.\Installa-FR2-Espansione-DLL-3.1.exe', '.\dist\Installa-FR2-Espansione-DLL-3.1.exe'
```

SHA-256 dell'installer di riferimento

```text
2a1f3ed3bd2d37d0f7cacad4381f9e7908801b9eb04e0f4dba144e1cbcd4def3
```

## Riproducibilità

Ambiente di riferimento con Python 3.12.8 x64, Zig 0.17.1 e csc.exe 14.8.10001.0 di .NET Framework. Versioni diverse possono dare impronte diverse. Mantieni `.gitattributes` nel repository per conservare i byte originali anche nei file di testo.

Il compilatore genera ogni volta una data e un identificativo del modulo. Lo script release_meta.py azzera la data e calcola l'identificativo dai contenuti appena compilati. Le date dei file compressi sono fisse. La verifica confronta l'intero risultato con le impronte di questa revisione.

## Sorgenti e dati di partenza

- `Sorgenti/Package.cs` e gli altri file C# generano il convertitore e l'installer. `events.c` e le intestazioni contengono la logica dell'espansione.
- `Sorgenti/Patch251` contiene una copia dei soli sorgenti e dati di base necessari alla compilazione e ai test. L'installer non distribuisce i plugin della patch.
- LocalAssets.cs verifica gli input e i risultati delle 789 trasformazioni mediante le impronte di manifest.txt. Generazione contiene le regole per i modelli, gli effetti e i percorsi. I file sono prodotti in una cartella temporanea dai dati locali di FR2 e FR3. Alla fine vengono applicate le correzioni della 3.1. Conserva FR2-Backup-Expansion per la disinstallazione.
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

Se cambiano i dati generati, aggiornare DataSignature in Package.cs dopo
un'installazione di riferimento. È la SHA-256 delle righe dati del manifest
senza intestazione, Expansion.ini e FR2X82.dll, ordinate con confronto
ordinale, unite da LF senza terminatore finale e codificate in UTF-8 senza BOM.
